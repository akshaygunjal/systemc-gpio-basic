Simple SystemC-based GPIO module with:
- Direction register (DIR)
- Data register (DATA)
- Input sampling logic
- Output driving logic
- VCD waveform generation
- Testbench included

To build and run:

mkdir build
cd build
cmake ..
make
./gpio_basic


Outputs:
- gpio_wave.vcd (waveform)
- console output with final GPIO read value
EOF
