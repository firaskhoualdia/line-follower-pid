# line-follower-pid
a PD controller for a line-follower robot.

**Setup**

a program designed for the micro controller Esp-32 in c++ to operate a line follower robot based on the control algorithme [PID].

**Control Algorithme**

Control logic is the infamous PID (Proportional Integral Derivative) though I saw fit to only use the P and D terms. The controller works by calculating the offset in relation to the black line using a sensor array. the result is called error. we multiply the error by the Kp(Proportional) and Kd (Derivative) terms to get the correction value which is the live input for the motors.
