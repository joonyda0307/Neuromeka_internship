/*
 * Controller.h
 *
 *  Created on: 2024. 11. 10.
 *      Author: Min Chul Kim
 */

#ifndef CONTROLLER_H_
#define CONTROLLER_H_

#pragma once

#include <iostream>
//#include "SCurveProfile.h"
#include "Trajectory.h"

class JointControl
{
/// Defines
public:

	typedef enum
	{
		TRAJECTORY_FOLLOW = 1,
		SET_TORQUE,
		SET_POSITION,
	}TYPE;

	typedef struct _JOINT_STATE
	{
		double x;
		double v;
		double a;

		// operator overloading
		_JOINT_STATE operator+(const _JOINT_STATE& other) const {
			_JOINT_STATE result;
	        result.x = this->x + other.x;
	        result.v = this->v + other.v;
	        result.a = this->a + other.a;
	        return result;
	    }
		_JOINT_STATE operator-(const _JOINT_STATE& other) const {
			_JOINT_STATE result;
	        result.x = this->x - other.x;
	        result.v = this->v - other.v;
	        result.a = this->a - other.a;
	        return result;
	    }

	}JOINT_STATE;


	typedef struct
	{
		double Kp;
		double Ki;
		double Kd;

		void set(double kp, double kd, double ki);
	}CONTROL_GAIN;


/// Variables
private:


public:
	TYPE controller_type = TRAJECTORY_FOLLOW;
	double joint_inertia = 1.;
	JOINT_STATE desired;
	JOINT_STATE current;
	JOINT_STATE error;

	TrapezoidTrajectory traj;
	double 	t_traj_start;	// trajectory start time

private:
	double error_sum;

	// Control Parameters
	CONTROL_GAIN gain={0.,0.,0};

	bool traj_finished = true;
	// Trajectory variable
	// SCurveProfile *s_curve_profile;


	double 	x_init, 			// x @ start time
			traj_target_x,
			traj_max_vel,
			traj_acc,
			traj_jerk;
	// bool 	is_trajectory_started = false;
	double 	t_previous; // time @ calculated the control output last
	double 	t; 		// current time

	double 	control_period = 0.00025;



/// Functions
public:
	JointControl(TYPE control_type = TRAJECTORY_FOLLOW)
	{
		controller_type = control_type;
		error_sum = 0.0;
	}
	~JointControl()
	{
		// if(s_curve_profile)
		// {
		// 	delete s_curve_profile;
		// }
	}
	// int set_traj_parameter(double max_vel, double acc, double jerk,
	// 				double current_x, double current_vel)
	// {
	// 	if(s_curve_profile) // if already exists, then delete
	// 	{
	// 		delete s_curve_profile;
	// 	}
	// 	s_curve_profile = new SCurveProfile(max_vel, acc, jerk, current_x, current_vel);
	
	// 	return 0;
	// }
	// int set_target_position(double pos, double time)
	// {
	// 	traj_target_x = pos;
	// 	t_init = time;
	// 	if(controller_type==TRAJECTORY_FOLLOW)
	// 	{
	// 		if(s_curve_profile!=nullptr)
	// 		{
	// 			s_curve_profile->SetTargetPosition(traj_target_x);
	// 		}
	// 		else
	// 		{
	// 			return -1;
	// 		}
	// 	}
	// 	return 0;
	// }
	void set_gain(double kp, double kd, double ki)
	{
		gain.Kp = kp;
		gain.Kd = kd;
		gain.Ki = ki;

	}
	double calculate_control_output(JOINT_STATE &actual, double current_time)
	{
		current = actual;

		error = desired - current;
		error_sum += error.x * control_period;
		double output =joint_inertia*(desired.a + gain.Kp*error.x + gain.Kd*error.v + gain.Ki*error_sum);

		return output;
	}
	void reset_error_sum(void)
	{
		error_sum = 0.0;
	}
	bool trajectory_is_done(void)
	{
		return traj_finished;
	// 	if(controller_type==TRAJECTORY_FOLLOW)
	// 	{

	// 		// if(s_curve_profile!=nullptr)
	// 		// {
	// 		// 	if(s_curve_profile->isDone())
	// 		// 	{
	// 		// 		return true;
	// 		// 	}
	// 		// 	else
	// 		// 		return false;
	// 		// }
	// 	}
	// 	return true;
	}
	void update_trajectory_data(double time)
	{
		double traj_time = time - t_traj_start;
		try
		{
			auto s = traj.sample(traj_time);
			desired.x = s.x;
			desired.v = s.v;
			desired.a = s.a;
			traj_finished = s.finished; 
		}
		catch(const std::exception& e)
		{
			std::cout << "\nError:" << e.what() << std::endl;
		}
		
	}
};


#endif /* CONTROLLER_H_ */
