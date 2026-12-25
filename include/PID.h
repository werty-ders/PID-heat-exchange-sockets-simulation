#pragma once

class PID{
    private:
        double Kp;
        double Ki;
        double Kd;
        double pr_error;
        double integral_error;
        double P_max;
        bool first_step;

    public:
        PID(double Kp_, double Ki_, double Kd_, double P_max_);

        double calculate_P(double T_set, double T_measured, double dt);
        void reset();
};