#pragma once
#include <systemc>

using namespace sc_core;

SC_MODULE(gpio_basic){

    sc_in<bool> pin_input;
    sc_out<bool> pin_output;

    bool DIR;
    bool DATA;

    sc_signal<bool> DIR_signal;
    sc_signal<bool> DATA_signal;

    SC_CTOR(gpio_basic):DIR(0),DATA(0){

        SC_METHOD(drive_output);
        sensitive<<DIR_signal << DATA_signal;
        dont_initialize();

        SC_METHOD(sample_input);
        sensitive<<pin_input;
        dont_initialize();

    }

    void sample_input(){
        if(DIR == 0){
            DATA = pin_input.read();
            DATA_signal.write(DATA);
        }
    }

    void drive_output(){
        if(DIR == 1){
            pin_output.write(DATA);
        }
    }

    void set_dir(bool output_val){
        DIR = output_val;
        DIR_signal.write(DIR);
    }

    void write(bool val){
        if(DIR == 1){
            DATA = val;
            DATA_signal.write(val);
        }
    }

    bool read(){
        return DATA;
    }
};