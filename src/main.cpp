#include <systemc>
#include "gpio_basic.h"

using namespace sc_core;

int sc_main(int, char**){

    sc_signal<bool> pin_in;
    sc_signal<bool> pin_out;

    gpio_basic gpio("gpio");
    gpio.pin_input(pin_in);
    gpio.pin_output(pin_out);

    // VCD Trace
    sc_trace_file* tf = sc_create_vcd_trace_file("gpio_wave");
    sc_trace(tf, pin_in,  "pin_in");
    sc_trace(tf, pin_out, "pin_out");

    // ----------------------------
    // TEST 1: Configure GPIO as OUTPUT and drive HIGH
    // ----------------------------

    gpio.set_dir(1);
    gpio.write(1);

    sc_start(10,SC_NS);

    // ----------------------------
    // TEST 2: Change output to LOW
    // ----------------------------

    gpio.write(0);
    sc_start(10,SC_NS);

    // ----------------------------
    // TEST 3: Switch to INPUT mode
    // Now external world controls pin_in
    // ----------------------------

    gpio.set_dir(0);   // INPUT mode

    // External device drives the pin
    pin_in.write(1);
    sc_start(10,SC_NS);

    pin_in.write(0);
    sc_start(10,SC_NS);

    // ----------------------------
    // TEST 4: Read GPIO in input mode
    // ----------------------------

    bool val = gpio.read();
    std::cout<<"Final GPIO read value = "<< val << std::endl;

    sc_close_vcd_trace_file(tf);

    return 0;
}