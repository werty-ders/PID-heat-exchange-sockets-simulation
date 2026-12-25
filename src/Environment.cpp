#include "Environment.h"
using namespace std;

Environment::Environment(double T_env_, double rate_){
    T_env = T_env_;
    rate = rate_;
}

double Environment::get_temperature() const{
    return T_env;
}

void Environment::step(double dt){
    T_env += rate * dt;
}
