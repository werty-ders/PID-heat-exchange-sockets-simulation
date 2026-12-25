#pragma once
#include <vector>
using namespace std;

class Object{
    private: 
        double T;
        double k;
        double c;
        double m;
        double C;
        int delay_step;
        vector<double> history;
        double T_del;
        
        double calculate_C() const;
        void update_T_del();
        void update_history();

    public:
        Object(double T_, double k_, double c_, double m_, int delay_step_);

        double get_temperature() const;
        double get_del_temperature() const;

        void step(double P, double T_env, double dt);
    };
