#include "SCurveProfile.h"
//#include "poly34.h"

using namespace std;

SCurveProfile::SCurveProfile(double setVel, double setAccel, double setJerk, double startPos, double startVel)
		: _maxVel(setVel), _maxAccel(setAccel), _maxJerk(setJerk), _startPos(startPos), _startVel(startVel)
{
	_maxJerk_abs=fabs(_maxJerk);
	if (_maxJerk_abs<param_epsilon)
		_vel_shape=VEL_SHAPE_TRAPZ;

	_isTimeBase=0;
	_abs_T=0;
	_abs_S=0;
	_tBase_total=0;
}
void SCurveProfile::SetStartPosition(double startPos)
{
	_startPos=startPos;
}
void SCurveProfile::SetParameters(double setVel, double setAccel, double setJerk, double startPos, double startVel)
{
	_maxVel=setVel;
	_maxAccel=setAccel;
	_maxJerk=setJerk;
	_startPos=startPos;
	_startVel=startVel;
}

//solving at^2 + bt + c = 0 to find suitable value of t (positive and smallest)
int SCurveProfile::_squareEquation_findT(double *t, double a, double b, double c)
{
	double delta=b*b - 4*a*c;
	double t1, t2;
	if (delta>0)
	{
		double delta_sqrt=sqrt(delta);
		t1=(-b + delta_sqrt)/(2*a);
		t2=(-b - delta_sqrt)/(2*a);

		//printf("t1, t2= %f, %f\n", t1, t2);

		if ((t1>=0) && (t2>=0))
		{
			if (t1<t2)
				(*t)=t1;
			else
				(*t)=t2;

			return 1;
		}
		else if (t1>=0)
		{
			(*t)=t1;
			return 1;
		}
		else if (t2>=0)
		{
			(*t)=t2;
			return 1;
		}
		else
		{
			return 0;
		}
	}
	else
		return 0;
}


void SCurveProfile::_trapezProfileInit()
{
	_vel_shape=VEL_SHAPE_TRAPZ;

	_T1=0; _T2=0; _T3=0;
	_S1=0; _S2=0; _S3=0;

	_t1=0; _v1=0; _s1=0; //s-curve segment not exist
	_t3=0; _v3=0; _s3=0;

	double T1=(_maxVel - _v0)/_maxAccel;
	double S1=_v0*T1+0.5*_maxAccel*T1*T1;

	//printf("S1, abs_S= %f, %f\n", S1, _abs_S);

	//there is not constant speed zone
	if (fabs(S1)>=_abs_S/2)
	{
		_s2=(_targetPos-_startPos)/2;

		int res = _squareEquation_findT(&_t2, _maxAccel/2, _v0, -_s2);
		if (res==1)
		{
			//printf("_t2 = %f\n", _t2);
			_v2=_v0+_maxAccel*_t2;
			_T1=_t2; _T2=0;	_T3=_T1;
			_S1=fabs(_s2); _S2=0; _S3=_S1;
			_abs_T=_T1+_T2+_T3;
			return;
		}
		else
		{
			_vel_shape=VEL_SHAPE_JERK_NONE;
			return;
		}

	}

	_t2=(_v2 - _v0)/_maxAccel;
	_s2=_v0*_t2 + 0.5*_maxAccel*_t2*_t2;

	_S1=fabs(_s2); _S3=_S1;
	_S2=_abs_S-2*_S1;

	_T1=_t2; _T3=_T1;
	_T2=_S2/fabs(_v2);

	_abs_T=_T1+_T2+_T3;

}

void SCurveProfile::_print_debug()
{
	printf("s,v,a,j,_inv_j=%f, %f, %f, %f, %f\n", _abs_S, _maxVel, _maxAccel, _maxJerk, _maxJerk_inv);

	printf("t123=%f, %f, %f\n", _t1, _t2, _t3);
	printf("T123=%f, %f, %f\n", _T1, _T2, _T3);

	printf("s123=%f, %f, %f\n", _s1, _s2, _s3);
	printf("S123=%f, %f, %f\n", _S1, _S2, _S3);
}

void SCurveProfile::SetTargetPosition(double targetPos)
{
	_targetPos=targetPos;
	_target_exist=1;
	_isDone=0;
	_state=0;
	_vel_shape=VEL_SHAPE_JERK_FULL;

	_t1=0; _t2=0; _t3=0;
	_v1=0; _v2=0;
	_s1=0; _s2=0; _s3=0;

	_T1=0; _T2=0; _T3=0;
	_S1=0; _S2=0; _S3=0;

	_vel=0;
	_accel=0, _accel_pre=0;

	_last_pos=_startPos;
	_abs_S=fabs(_targetPos-_startPos);

	_v0=_startVel;

	_maxVel_abs=fabs(_maxVel);
	_maxAccel_abs=fabs(_maxAccel);
	_maxAccel2=_maxAccel*_maxAccel;

	_minJerk=_maxAccel2/fabs(_maxVel-_startVel); //FIXME
	if (_maxJerk_abs>param_epsilon)
	{
		_maxJerk_abs=fabs(_maxJerk);
		if (_maxJerk_abs<_minJerk){
			_maxJerk_abs=_minJerk;
		}
	}

	if (_targetPos<_startPos)
		_sign=-1;
	else
		_sign=1;

	_maxVel=_maxVel_abs*_sign;
	_maxAccel=_maxAccel_abs*_sign;
	_maxJerk=_maxJerk_abs*_sign;

	_v0=_startVel;
	_v3=_maxVel;

	if (_maxJerk_abs>param_epsilon)
	{
		_maxJerk_inv=1.0/_maxJerk;
	}
	init();

	if (_isTimeBase)
	{
		//printf("TimeBase\n");
		double Th=_tBase_total/2;
		double Sh=_v0*Th+0.5*_maxAccel*Th*Th;
		if (fabs(Sh) <= _abs_S/2) //will be triangle profile
		{
			_T1=Th; _T2=0; _T3=_T1;
			_v2=_v0 + _maxAccel*_T1;
			_trapezProfileInit();
			return;
		}

		//printf("2\n");
		//printf("aT, aS = %f, %f\n", _tBase_total, _abs_S);
		//printf("_maxAccel, _tBase_total = %f, %f\n", _maxAccel, _tBase_total);
		int res = _squareEquation_findT(&_T1, _maxAccel_abs, -_maxAccel_abs*_tBase_total, _abs_S);

		//printf("res, T1 = %i, %f\n", res, _T1);

		if (res==1)
		{
			_v2=_v0 + _maxAccel*_T1;
			_trapezProfileInit();
			return;
		}
		else
		{
			_isTimeBase=0;
			return;
		}
	}

	//if ((_S1>=_abs_S/2) || (_maxJerk_abs<=param_epsilon))
	if (_maxJerk_abs<=param_epsilon) //trapezoidal profile, requested by user
	{
		//_S1=_abs_S/2; _S2=0; _S3=_S1;
		_v2=_maxVel;
		_trapezProfileInit();

		//printf("Trapz\n");
		//_print_debug();
		return;
	}

	_S2=_abs_S-2*_S1;
	if (_maxVel_abs>param_epsilon)
	{
		_T2=fabs(_S2)/_maxVel_abs;
		_abs_T=_T1+_T2+_T3;
	}

	/*
	 * Short distance s-curve:
	 * 	use two 'perfect' s-curve segments (avoid constant speed zone)
	 *	velocity, acceleration are variables
	 *	notes:
	 *		one s-curve distance: _abs_S/2 = (vs^2 - vo^2)/as
	 *
	 */
	double half_abs_S=_abs_S/2;

	if (_S1>=half_abs_S)
	{
		_S1=half_abs_S;

		/*
		_maxVel=sqrt(half_abs_S/_maxJerk_abs + _v0*_v0)*_sign;
		_T1=2*sqrt(2*(_maxVel-_v0)/_maxJerk); //FIXME
		_maxAccel=0.5*_maxJerk*_T1;
		_maxAccel2=_maxAccel*_maxAccel;
		*/

		_T1 = cbrt(8*half_abs_S/_maxJerk_abs);
		_maxAccel=0.5*_maxJerk*_T1;
		_maxVel=0.25*_maxJerk*_T1*_T1;
		_maxAccel2=_maxAccel*_maxAccel;

		_maxVel_abs=fabs(_maxVel);
		_maxAccel_abs=fabs(_maxAccel);

		//FIXME, this is only for zero initial velocity case
		_t1=_T1/2.0;
		_v1=_maxVel/2.0;
		_s1=(_v0 + _maxAccel2*_maxJerk_inv/6.0)*(_maxAccel*_maxJerk_inv);// [vo + as2/(6 jm)] as/ jm;

		_t2=0;
		_v2=_maxVel/2.0;
		_s2=0;

		_S2=0;
		_T2=0;

		_t3=_t1;
		_v3=_maxVel;
		_s3=(_v2 + _maxAccel2*_maxJerk_inv/3.0)*(_maxAccel*_maxJerk_inv); //[v2 + as2/(3 jm)] as/ jm;


		_S3=_S1;
		_T3=_T1;

		_abs_T=_T1+_T2+_T3;

//		printf("short s-curve\n");
//		_print_debug();
	}


}


void SCurveProfile::init() {

	if ( (_maxJerk_abs>param_epsilon) &&  (_maxAccel_abs>param_epsilon) )
	{
		//int res=0;
		//double t_root[3];
		//1st portion, s-curve

		_t1= _maxAccel_abs*fabs(_maxJerk_inv);
		_v1= _v0 + _maxAccel2*_maxJerk_inv*0.5; //v1 = vo + as2/(2jm)
		_s1= (_v0 + _maxAccel2*_maxJerk_inv/6.0)*(_maxAccel*_maxJerk_inv);// [vo + as2/(6 jm)] as/ jm

//		//distance is too short
//		double half_abs_S=_abs_S/2;
//		double abs_s1, abs_s2;
//		abs_s1=fabs(_s1);
//		if (abs_s1>=half_abs_S)
//		{
//			_s1=half_abs_S*_sign;
//			//res=SolveP3(t_root, 0, _v0*6*_maxJerk_inv, -_s1*6*_maxJerk_inv);
//			_t1=cbrt(_abs_S*3*_maxJerk_inv); //assumption that V0=0
//			_v1=_maxJerk*_t1*_t1/2.0;
//			_vel_shape=VEL_SHAPE_JERK_ONLY;
//
//			_v2=0; _t2=0; _s2=0;
//			_v3=0; _t3=0; _s3=0;
//			_T1=_t1; _T2=0;	_T3=_T1;
//			_S1= fabs(_s1); _S2=0;_S3=_S1;
//
//			return;
//		}

		//2nd portion, linear
		_v2= _maxVel - _maxAccel2*_maxJerk_inv*0.5;//v2 = vs- as2/(2 jm)
		_t2= fabs(_v2-_v1)/_maxAccel_abs;
		_s2= _v1*_t2 + _maxAccel*_t2*_t2*0.5;//v1 (T - 2t1)+ as (T - 2 t1)2/2

//		abs_s2=fabs(_s2);
//		if ((abs_s1+abs_s2) >=half_abs_S)
//		{
//			_s2=(half_abs_S-abs_s1)*_sign;
//			double delta=_v1*_v1  - 2*_maxAccel*_s2;
//			double t21, t22;
//			if (delta>0)
//			{
//				double delta_sqrt=sqrt(delta);
//				t21=(-_v1 + delta_sqrt)/_maxAccel;
//				t22=(-_v1 - delta_sqrt)/_maxAccel;
//				if ((t21>0) && (t21 > fabs(t22)))
//					_t2=t21;
//				else if ((t22>0) && (t22 > fabs(t21)))
//					_t2=t22;
//				else
//				{
//					_vel_shape=VEL_SHAPE_JERK_NONE;
//					return;
//				}
//
//				_v2=_v1+_maxAccel*_t2;
//
//				_v3=0; _t3=0; _s3=0;
//				_T1=_t1+_t2; _T2=0;	_T3=_T1;
//				_S1= fabs(_s1)+fabs(_s2); _S2=0;_S3=_S1;
//			}
//			else
//			{
//				_vel_shape=VEL_SHAPE_JERK_NONE;
//				return;
//			}
//		}

		_s3= (_v2 + _maxAccel2*_maxJerk_inv/3.0)*(_maxAccel*_maxJerk_inv); //[v2 + as2/(3 jm)] as/ jm
		//3rd portion, s-curve
		_t3= _t1;

		/*
		 * need to check this case more
		 */

		_T1= _t1 + _t2 + _t3;
		_T3= _T1;

		_S1= fabs(_s1) + fabs(_s2) + fabs(_s3);
		_S3=_S1;

	}
}

int  SCurveProfile::_computeTrapzPortion(double *pCurPos, double *pCurVel, double *pCurAccel, double t)
{
	return 0;
}

void SCurveProfile::SetTimeBase(double baseTime)
{
	if (baseTime>0){
		_tBase_total=baseTime;
		_abs_T=_tBase_total;
		_isTimeBase=1;
	}
}


int  SCurveProfile::_computeSCurvePortion(double *pCurPos, double *pCurVel, double *pCurAccel, double t)
{
	double dt=t;
	double dt2=dt*dt;
	double dt3=dt2*dt;

	if(t<_t1) //1st portion, s-curve
	{
		_jerk=_maxJerk;
		*pCurAccel=_maxJerk*t;
		*pCurVel= _v0+_maxJerk*dt2*0.5;
		*pCurPos= _v0*t + _maxJerk*dt3/6.0;
		return 1;
	}
	else if ( (_t2>0) && ((t<(_t1+_t2))) ) //2nd portion, linear acceleration
	{
		dt= t -_t1;
		dt2= dt*dt;
		_jerk= 0;
		*pCurAccel= _maxAccel;
		*pCurVel= _v1+_accel*dt;
		*pCurPos= _s1 + _v1*dt + _accel*dt2*0.5;
		return 2;
	}
	else if(t<=_T1) //3rd portion, s-curve
	{
		dt= t-(_t1+_t2);
		dt2= dt*dt;
		dt3= dt2*dt;
		_jerk= _maxJerk;
		*pCurAccel= _maxAccel - _maxJerk*dt;
		*pCurVel= _v2 + _maxAccel*dt - _maxJerk*dt2*0.5;
		*pCurPos=_last_pos= _s1 + _s2 + _v2*dt + _maxAccel*dt2*0.5 - _maxJerk*dt3/6.0;
		return 3;
	}

	return 0;
}


double SCurveProfile::GetTotalTime(void)
{
	return _abs_T;
}

int SCurveProfile::ProfileUpdate(double *pCurPos, double *pCurVel, double *pCurAccel, double t)
{
	if ( _abs_S<=param_epsilon)
	{
		_isDone=1;
		_state=0;
		_isTimeBase=0;
		*pCurPos=_startPos;
		*pCurVel=0;
		*pCurAccel=0;
		return _isDone;
	}
	double dt=t;
	double dt2;

	if(t<=_T1) //1st portion, s-curve, acceleration
	{
		dt=t;
		if (_vel_shape==VEL_SHAPE_JERK_FULL)
		{
			if (_computeSCurvePortion(&_pos, &_vel, &_accel, dt)>0){
				_pos+=_startPos;
				if (_jerk!=0)
				{
					if (_accel>_accel_pre)
						_jerk=_maxJerk_abs;
					else
						_jerk=-_maxJerk_abs;
				}
				_state=1;
			}
		}
		else if (_vel_shape==VEL_SHAPE_TRAPZ)
		{
			dt2= dt*dt;
			_jerk= 0;
			_accel= _maxAccel;
			_vel=  _v0+_accel*dt;

			_last_pos= _v0*dt + _accel*dt2*0.5;
			_pos=_startPos + _last_pos;

			_state=1;
		}
	}
	else if ((_T2>0) && (t<=(_T1+_T2)) ) //2nd portion, linear velocity
	{
		dt=t-_T1;
		_jerk= 0;
		_accel= 0;
		if (_vel_shape==VEL_SHAPE_JERK_FULL)
			_vel= _maxVel;
		else if (_vel_shape==VEL_SHAPE_TRAPZ)
			_vel= _v2;
		//_pos= _startPos + (_s1+_s2+_s3) + _vel*dt;
		_pos= _startPos + _S1*_sign + _vel*dt;
		_state=2;
	}
	else if(t<=_abs_T) //3rd portion, s-curve, deceleration
	{
		if (_vel_shape==VEL_SHAPE_JERK_FULL)
		{
			dt=_abs_T-t;
			if (_computeSCurvePortion(&_pos, &_vel, &_accel, dt)>0){
				_pos=_targetPos-_pos;
				_accel=-_accel;
				if (_jerk!=0)
				{
					if (_accel>_accel_pre)
						_jerk=_maxJerk_abs;
					else
						_jerk=-_maxJerk_abs;
				}
				_state=3;
			}
		}
		else if (_vel_shape==VEL_SHAPE_TRAPZ)
		{
			dt=t-(_T1+_T2);
			dt2= dt*dt;
			_jerk= 0;
			_accel= -_maxAccel;
			_vel=  _v2 + _accel*dt;
			_pos= _startPos +(_S1+_S2)*_sign + _v2*dt + _accel*dt2*0.5;
			_state=3;
		}
	}
	else{ //t>_abs_T
		if (_state==3)
		{
			_isDone=1;
			_state=0;
			_isTimeBase=0;
		}
	}

	_accel_pre=_accel;

	if ( ((_state>0) && (_state<4)) || (_isDone))
	{
		*pCurPos=_pos;
		*pCurVel=_vel;
		*pCurAccel=_accel;
	}
	return _isDone;
}
