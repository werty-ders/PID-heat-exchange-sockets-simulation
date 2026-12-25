#define WIN32_LEAN_AND_MEAN
#include <iostream>
#include <stdexcept>
#include <Windows.h>
#include <thread>
#include <chrono>
#include <fstream>
#include <string>
#include "Environment.h"
#include "Object.h"
#include "PID.h"
#include "Socket.h"
using namespace std;

void open_file(ofstream& file, const string& filename){
    bool save_results;
    cout << "Записать результаты работы программы в файл? (Введите 0(нет) или 1(да))" << endl;
    cin >> save_results;
    if(save_results == true){
        file.open(filename);
        if (!file.is_open()){
            throw runtime_error("Невозможно открыть файл");
        }
        file << "\xEF\xBB\xBF";
        file << "Время;Заданная температура;Температура датчика;Мощность;Температура среды;Температура жидкости;Ошибка;Отклонение показаний датчика" << endl;
    }
}

void write_results(ofstream& file, const Object& object, const Environment& environment, double t, double T_set, double P){
    if (!file.is_open()){
        return;
    }
    double T_del = object.get_del_temperature();
    double T = object.get_temperature();
    double T_env = environment.get_temperature();
    file << t << ";" << T_set << ";" << T_del << ";" << P << ";" << T_env << ";" << T << ";" << T_set - T << ";" << abs(T - T_del) << endl;
}

void run_simulation(){
    ofstream file;
    string filename;
    cout << "Введите имя файла" << endl;
    cin >> filename;
    open_file(file, filename);

    Environment environment(20, 0);
    Object object(20, 20, 4200, 2, 5);
    PID pid(100, 1, 10, 2000);

    double dt = 1;
    int t_ms = int(dt * 1000);
    double T_set = 60;
    double t_max = 30;
    bool real_time;
    cout << "Запустить симуляцию в реальном времени? (Введите 0(нет) или 1(да))" << endl;
    cin >> real_time;

    cout << "Время\t\tЗаданная_температура\t\tТемпература_датчика\t\tМощность\t\tТемпература_среды\t\tТемпература_жидкости" << endl;

    for(double t = 0; t <= t_max; t += dt){
        double T_del = object.get_del_temperature();
        double P = pid.calculate_P(T_set, T_del, dt);
        double T_env = environment.get_temperature();
        double T = object.get_temperature();

        write_results(file, object, environment, t, T_set, P);

        cout << t << "\t\t" << T_set << "\t\t\t\t" << T_del << "\t\t\t\t" << P << "\t\t\t" << T_env << "\t\t\t\t" << T << endl;

        object.step(P, T_env, dt);
        environment.step(dt);

        if(real_time == true){
            this_thread::sleep_for(chrono::milliseconds(t_ms));
        }
    }
    file.close();
}

void run_server(){
    ofstream file;
    string filename;
    cout << "Введите имя файла" << endl;
    cin >> filename;
    open_file(file, filename);

    Object object(20, 20, 4200, 2, 5);
    Environment environment(20, 0);
    Socket socket(7719);

    double dt = 1;
    int t_ms = int(dt * 1000);
    double T_set = 60;
    double t_max = 10;
    bool real_time;
    cout << "Запустить симуляцию в реальном времени? (Введите 0(нет) или 1(да))" << endl;
    cin >> real_time;

    cout << "Ожидание подключения" << endl;
    socket.start_server();
    cout << "ПИД-регулятор подключён" << endl;

    cout << "Время\t\tЗаданная_температура\t\tТемпература_датчика\t\tМощность\t\tТемпература_среды\t\tТемпература_жидкости" << endl;

    for(double t = 0; t <= t_max; t += dt){
        double T_del = object.get_del_temperature();
        double T = object.get_temperature();
        socket.send_data(T_del);
        double P = socket.receive_data();
        double T_env = environment.get_temperature();

        write_results(file, object, environment, t, T_set, P);

        cout << t << "\t\t" << T_set << "\t\t\t\t" << T_del << "\t\t\t\t" << P << "\t\t\t" << T_env << "\t\t\t\t" << T << endl;

        object.step(P, T_env, dt);
        environment.step(dt);

        if(real_time == true){
            this_thread::sleep_for(chrono::milliseconds(t_ms));
        }
    }
    file.close();
}

void run_client(){
    PID pid(100, 1, 10, 2000);
    Socket socket(7719);

    double dt = 1;
    double T_set = 60;
    double t_max = 10;

    cout << "Подключение к серверу" << endl;
    socket.connect_server();
    cout << "Сервер подключён" << endl;

    for(double t = 0; t <= t_max; t += dt){
        double T_del = socket.receive_data();
        double P = pid.calculate_P(T_set, T_del, dt);
        socket.send_data(P);
    }
}

void print_menu(){
    cout << "---Симуляция теплообменного аппарата" << endl;
    cout << "1. Автономное моделирование" << endl;
    cout << "2. Запуск сервера" << endl;
    cout << "3. Подключение ПИД-регулятора" << endl;
    cout << "0. Выход" << endl;
}

int main(){
    sockpp::initialize();
    SetConsoleOutputCP(CP_UTF8);

    int choice = -1;
    while (choice != 0){
        try{
            print_menu();
            cout << "Выберите пункт меню" << endl;
            cin >> choice;

            switch (choice){
                case 1:
                    run_simulation();
                    break;

                case 2:
                    run_server();
                    break;
                
                case 3:
                    run_client();
                    break;
                
                case 0:
                    cout << "Завершение программы.........." << endl;
                    break;
                
                default:
                    cout << "Неверное значение попробуйте ещё раз" << endl;
                    break;
            }
        }
        catch(const exception& e){
            cerr<<e.what()<<endl;
        }

    }
    return 0;
}
