#ifndef __S_CURVE_PROFILE_H__
#define __S_CURVE_PROFILE_H__
#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <bits/stdc++.h>

#define param_epsilon	(0.0001)

/**
 * S-Curve profile generation (constant jerk)
 * Author: 	Ho Tam (thanhtam.h[at]gmail.com)
 * Website: SimpleRobot.net
 * Since:	May-2019
 */

#define VEL_SHAPE_JERK_NONE			0
#define VEL_SHAPE_JERK_ONLY			1 //up with jerk and down
#define VEL_SHAPE_JERK_LNR			2 //up with jerk + linear and down
#define VEL_SHAPE_JERK_LNR_JERK		3 //up with jerk+linear+jerk and down
#define VEL_SHAPE_JERK_FULL			4 //full shape
#define VEL_SHAPE_TRAPZ				5 //trapezoidal



class SCurveProfile {
	public:	

		SCurveProfile(double setVel, double setAccel, double setJerk, double startPos, double startVel);
		void init();

		void SetParameters(double setVel, double setAccel, double setJerk, double startPos, double startVel);

		void SetTimeBase(double baseTime); //if baseTime>0 this become time base profile (velocity depends on Time)

		void SetStartPosition(double startPos);
		void SetTargetPosition(double targetPos);

		int ProfileUpdate(double *pCurPos, double *pCurVel, double *pCurAccel, double t);

		double GetTotalTime(void);
		double GetCurJerk(void){return _jerk;};

		int isDone(){return _isDone;};

	private:

		void _init();
		void _print_debug();

		int _computeSCurvePortion(double *pCurPos, double *pCurVel, double *pCurAccel, double t);
		void _trapezProfileInit();
		int _computeTrapzPortion(double *pCurPos, double *pCurVel, double *pCurAccel, double t);

		int _squareEquation_findT(double *t, double a, double b, double c);

		double _maxVel;
		double _maxAccel;
		double _maxJerk;
		double _startPos;
		double _startVel;
		double _pos;
		double _vel;
		double _accel;
		double _jerk;

		double _accel_pre;

		double _minJerk;

		double _targetPos;

		double _last_pos;

		int _target_exist;

		//internal variables

		double _sign;

		double _maxVel_abs;
		double _maxAccel_abs;
		double _maxJerk_abs;

		double _maxAccel2; //_maxAccel^2
		double _maxJerk_inv; //1/_maxJerk

		int _state;
		int _vel_shape;
		int _isTimeBase;

		//s-curve data
		double _s1, _s2, _s3;
		double _t1, _t2, _t3;
		/*
		 * 0->_t1: 		jerk = maxJerk
		 * _t1->_t2:	jerk = 0
		 * _t2->_t3:	jerk = -maxJerk
		 */
		double _v0, _v1, _v2, _v3;

		//whole profile times, distances
		double _T1, _T2, _T3, _abs_T, _tBase_total;
		double _S1, _S2, _S3, _abs_S;

		int _isDone;
};
#endif //__S_CURVE_PROFILE_H__
