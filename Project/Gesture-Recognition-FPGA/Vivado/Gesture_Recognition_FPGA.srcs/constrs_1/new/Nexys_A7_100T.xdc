
## Nexys A7-100T: 100 MHz onboard clock
## FPGA: XC7A100T-CSG324-1
## Clock pin: E3

set_property PACKAGE_PIN E3 [get_ports {clk_in1_0}]

set_property IOSTANDARD LVCMOS33 [get_ports {clk_in1_0}]

## Clock period is already defined by Clock Wizard IP.
## Do not add another create_clock command here.
