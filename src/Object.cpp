#include <stdexcept>
#include "Object.h"
using namespace std;

double Object::calculate_C() const{
    return m * c;
}

void Object::update_T_del(){
    if (delay_step == 0){
        T_del = T;
    }
    else{
        T_del = history[0];
    }
}

void Object::update_history(){
    if (delay_step > 0){
        double T_history1 = history[delay_step - 1];
        history[delay_step - 1] = T;
        for (int i = delay_step - 2; i >= 0; i--){
            double T_history2 = history[i];
            history[i] = T_history1; 
            T_history1 = T_history2;
        }
    }
}

Object::Object(double T_, double k_, double c_, double m_, int delay_step_){
    T = T_;

    if (k_ < 0){
        throw invalid_argument("Потери не должны быть отрицательными");
    }
    k = k_;

    if (c_ <= 0){
        throw invalid_argument("Удельная теплоёмкость должна быть больше нуля");
    }
    c = c_;

    if (m_ <= 0){
        throw invalid_argument("Масса должна быть больше нуля");
    }
    m = m_;

    C = calculate_C();

    if (delay_step_ < 0){
        throw invalid_argument("Число шагов запаздывания не должно быть отрицательным");
    }
    delay_step = delay_step_;

    history.resize(delay_step, T);

    T_del = T;
}

double Object::get_temperature() const{
    return T;
}

double Object::get_del_temperature() const{
    return T_del;
}

void Object::step(double P, double T_env, double dt){
    double P_loss = k * (T - T_env);
    double P_net = P - P_loss;
    T += (P_net / C) * dt;

    update_T_del();
    update_history();
}
