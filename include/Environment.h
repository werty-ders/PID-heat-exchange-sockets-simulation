#pragma once

class Environment{
    private:
        double T_env;
        double rate;
    
    public:
        Environment(double T_env_, double rate_);

        double get_temperature() const;
        
        void step(double dt);
};