#include <stdexcept>
#include "PID.h"
using namespace std;

PID::PID(double Kp_, double Ki_, double Kd_, double P_max_){
    Kp = Kp_;
    Ki = Ki_;
    Kd = Kd_;

    if (P_max_ <= 0){
        throw invalid_argument("Максимальная мощность должна быть больше нуля");
    }
    P_max = P_max_;

    pr_error = 0;
    integral_error = 0;
    first_step = true;
}

double PID::calculate_P(double T_set, double T_measured, double dt){
    double error = T_set - T_measured;
    double new_integral_error = integral_error;
    new_integral_error += error * dt;

    double p, i, d;
    p = Kp * error;
    i = Ki * new_integral_error;
    if (first_step == true){
        d = 0;
    }
    else{
        d = Kd * (error - pr_error) / dt;
    }

    double new_P = p + i + d;
    pr_error = error;
    first_step = false;
    if (!((new_P > P_max && error > 0) || (new_P < 0 && error < 0))){
        integral_error = new_integral_error;
    }

    double P = new_P;

    if (P > P_max){
        P = P_max;
    }
    if (P < 0){
        P = 0;
    }

    return P;
}

void PID::reset(){
    pr_error = 0;
    integral_error = 0;
    first_step = true;
}
