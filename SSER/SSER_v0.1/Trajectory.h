#pragma once
#include <algorithm>
#include <cmath>
#include <stdexcept>

/*
 * TrapezoidTrajectory (patched)
 * - 한국어 주석, 코드 스타일: 중괄호는 다음 줄
 * - 기능:
 *   1) Trapezoid/Triangular 자동 전환 (등속 구간 길이가 음수면 삼각형)
 *   2) 초기/종단 속도 v0, v1 지원
 *   3) plan()이 샘플링 초기속도 자동 동기화 (sample(0).v == v0 보장)
 *   4) 진행 중 리플랜 시, 현재 (x,v)를 넣어 연속 이동 가능
 */
class TrapezoidTrajectory
{
public:
    struct State
    {
        double t;     // [s] 샘플 시각
        double x;     // [unit] 위치
        double v;     // [unit/s] 속도
        double a;     // [unit/s^2] 가속도
        bool   finished;
    };

    TrapezoidTrajectory()
    {
        resetAll_();            // 전체 초기화(파라미터 포함)
    }

    // 최대속도, 최대가속도 설정
    void setParameters(double v_max, double a_max)
    {
        v_max_ = abs(v_max);
        a_max_ = abs(a_max);
    }

    // 궤적 계획: x0 -> x1, 초기속도 v0, 종단속도 v1 (기본 0)
    void plan(double x0, double x1, double v0 = 0.0, double v1 = 0.0)
    {
        if (a_max_ <= 0.0 || v_max_ <= 0.0)
        {
            throw std::runtime_error("Trajectory: setParameters should be called!\n");
        }

        clearPlanOnly_();   // 이전 궤적 상태만 초기화(파라미터 보존)

        x0_ = x0;
        x1_ = x1;

        dx_ = x1_ - x0_;
        if (std::abs(dx_) < 1e-12)
        {
            // 이동 없음
            dir_ = 1.0;
            t1_ = t2_ = t3_ = 0.0;
            t_acc_end_ = t_flat_end_ = T_ = 0.0;
            x_acc_end_p_ = x_flat_end_p_ = 0.0;
            v_peak_ = std::max(std::abs(v0), std::abs(v1));
            tri_ = false;
            planned_ = true;
            v0_start_proj_ = 0.0;  // 의미 없음
            return;
        }

        dir_ = (dx_ > 0.0) ? 1.0 : -1.0;

        // 목표 방향으로 투영된 초기/종단 속도
        const double v0p = dir_ * v0;
        const double v1p = dir_ * v1;

        // 샘플링 초기속도 자동 동기화
        v0_start_proj_ = v0p;

        const double D = std::abs(dx_);
        const double a = a_max_;

        // 사다리꼴 가정: v0p -> v_max_eff -> v1p
        const double v_max_eff = std::max(v_max_, std::max(std::abs(v0p), std::abs(v1p)));

        const double t1_cand = std::max(0.0, (v_max_eff - v0p) / a);
        const double d1      = v0p * t1_cand + 0.5 * a * t1_cand * t1_cand;

        const double t3_cand = std::max(0.0, (v_max_eff - v1p) / a);
        const double d3      = v_max_eff * t3_cand - 0.5 * a * t3_cand * t3_cand;

        const double d_rem   = D - (d1 + d3);

        if (d_rem >= -1e-12)
        {
            // 사다리꼴(등속 구간 존재 또는 극소)
            tri_    = false;
            t1_     = t1_cand;
            t2_     = std::max(0.0, d_rem / v_max_eff);
            t3_     = t3_cand;
            v_peak_ = v_max_eff;
        }
        else
        {
            // 거리 부족 → 삼각형(등속=0). v_peak 를 내림.
            // D = ((v_p^2 - v0p^2) + (v_p^2 - v1p^2)) / (2a)
            // => v_p^2 = (2aD + v0p^2 + v1p^2)/2
            const double vp2 = (2.0 * a * D + v0p * v0p + v1p * v1p) * 0.5;
            double vp = std::sqrt(std::max(0.0, vp2));
            // 수치 안전: v0p, v1p보다 작지 않게
            vp = std::max(vp, std::max(v0p, v1p));

            tri_    = true;
            v_peak_ = vp;
            t1_     = std::max(0.0, (v_peak_ - v0p) / a);
            t2_     = 0.0;
            t3_     = std::max(0.0, (v_peak_ - v1p) / a);
        }

        // 구간 경계 시각
        t_acc_end_  = t1_;
        t_flat_end_ = t1_ + t2_;
        T_          = t1_ + t2_ + t3_;

        // 누적 변위(+방향 기준) 사전 계산
        x_acc_end_p_  = v0p * t1_ + 0.5 * a * t1_ * t1_;
        x_flat_end_p_ = x_acc_end_p_ + v_peak_ * t2_;

        planned_ = true;
    }

    // 총 소요 시간
    double totalTime() const
    {
        return planned_ ? T_ : 0.0;
    }

    // 시각 t에서 상태 샘플링
    State sample(double t) const
    {
        if (!planned_)
        {
            throw std::runtime_error("Failed: Not Planned");
        }

        State s{};
        s.t = t;

        // 이동 없음 처리
        if (std::abs(dx_) < 1e-12)
        {
            s.x = x0_;
            s.v = 0.0;
            s.a = 0.0;
            s.finished = (t >= 0.0);
            return s;
        }

        const double a   = a_max_;
        const double v0p = v0_start_proj_;     // ← plan에서 자동 설정됨

        double xp = 0.0;   // +방향 기준 누적 변위
        double vp = 0.0;   // +방향 기준 속도
        double ap = 0.0;   // +방향 기준 가속도

        if (t <= 0.0)
        {
            // 계획 시작 이전 시점
            xp = 0.0;
            vp = v0p;
            ap = 0.0;
        }
        else if (t < t_acc_end_)
        {
            // 가속: v = v0p + a t, x = v0p t + 0.5 a t^2
            xp = v0p * t + 0.5 * a * t * t;
            vp = v0p + a * t;
            ap = a;
        }
        else if (t < t_flat_end_)
        {
            // 등속
            const double dt = t - t_acc_end_;
            xp = x_acc_end_p_ + v_peak_ * dt;
            vp = v_peak_;
            ap = 0.0;
        }
        else if (t < T_)
        {
            // 감속: v = v_peak - a dt, x = x_flat_end + v_peak dt - 0.5 a dt^2
            const double dt = t - t_flat_end_;
            xp = x_flat_end_p_ + v_peak_ * dt - 0.5 * a * dt * dt;
            vp = v_peak_ - a * dt;   // 종단에서 정확히 v1p가 되도록 clamp 제거
            ap = -a;
        }
        else
        {
            // 종료 이후
            xp = std::abs(dx_);
            vp = 0.0;
            ap = 0.0;
        }

        // 방향/원점 복원
        s.x = x0_ + dir_ * xp;
        s.v = dir_ * vp;
        s.a = dir_ * ap;
        s.finished = (t >= T_ - 1e-12);
        return s;
    }

    // 정보/헬퍼
    bool isPlanned()     const { return planned_; }
    bool isTrapezoid()   const { return planned_ && !tri_; }
    bool isTriangular()  const { return planned_ &&  tri_; }
    double peakVelocity()const { return v_peak_; }
    double tAcc()        const { return t1_; }
    double tCruise()     const { return t2_; }
    double tDec()        const { return t3_; }

    // (옵션) 샘플러 초기속도 수동 덮어쓰기: 외부 추정 보정 등 특수상황용
    void setInitialVelocityForSampling(double v0_world)
    {
        v0_start_proj_ = (dir_ >= 0.0 ? v0_world : -v0_world);
    }

private:
    // 파라미터 포함 전체 초기화
    void resetAll_()
    {
        v_max_ = 0.0;
        a_max_ = 0.0;
        clearPlanOnly_();
    }

    // 현재 궤적 상태만 초기화(파라미터 보존)
    void clearPlanOnly_()
    {
        x0_ = x1_ = 0.0;
        dx_ = 0.0;
        dir_ = 1.0;

        t1_ = t2_ = t3_ = 0.0;
        t_acc_end_ = t_flat_end_ = T_ = 0.0;

        x_acc_end_p_ = x_flat_end_p_ = 0.0;
        v_peak_ = 0.0;

        tri_ = false;
        planned_ = false;

        v0_start_proj_ = 0.0;
    }

private:
    // 최대치
    double v_max_ = 0.0;   // [unit/s]
    double a_max_ = 0.0;   // [unit/s^2]

    // 계획 결과
    double x0_ = 0.0, x1_ = 0.0, dx_ = 0.0, dir_ = 1.0;
    double t1_ = 0.0, t2_ = 0.0, t3_ = 0.0;
    double t_acc_end_ = 0.0, t_flat_end_ = 0.0, T_ = 0.0;
    double x_acc_end_p_ = 0.0, x_flat_end_p_ = 0.0;
    double v_peak_ = 0.0;
    bool   tri_ = false;
    bool   planned_ = false;

    // 샘플러용 초기속도(목표 방향 투영값)
    double v0_start_proj_ = 0.0;
};
