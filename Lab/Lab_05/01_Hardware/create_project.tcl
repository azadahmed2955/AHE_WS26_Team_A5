# Vivado 2025.1: staged hardware setup. Run in Tcl Console.
set root [file dirname [file normalize [info script]]]
set boards [get_board_parts -quiet *nexys-a7-100t*]
if {[llength $boards] == 0} {error "Install Digilent Nexys A7-100T board files first"}
create_project lab05 [file join $root build] -part xc7a100tcsg324-1
set_property board_part [lindex $boards end] [current_project]
create_bd_design system
create_bd_cell -type ip -vlnv xilinx.com:ip:microblaze:* microblaze_0
# Automation options are release-dependent; use GUI for processor and board MIG binding.
foreach {type name} {axi_timer axi_timer_0 axi_intc axi_intc_0 axi_uartlite axi_uartlite_0 axi_gpio axi_gpio_0 axi_gpio axi_gpio_1} {
 create_bd_cell -type ip -vlnv xilinx.com:ip:${type}:* $name
}
set_property -dict [list CONFIG.C_BAUDRATE {9600}] [get_bd_cells axi_uartlite_0]
set_property -dict [list CONFIG.C_IS_DUAL {1} CONFIG.C_GPIO_WIDTH {16} CONFIG.C_GPIO2_WIDTH {16} CONFIG.C_ALL_INPUTS {1} CONFIG.C_ALL_OUTPUTS_2 {1}] [get_bd_cells axi_gpio_0]
set_property -dict [list CONFIG.C_IS_DUAL {1} CONFIG.C_GPIO_WIDTH {8} CONFIG.C_GPIO2_WIDTH {8} CONFIG.C_ALL_OUTPUTS {1} CONFIG.C_ALL_OUTPUTS_2 {1}] [get_bd_cells axi_gpio_1]
save_bd_design
puts "Initial IP created. Complete board automation and connections using HARDWARE.txt before running export.tcl."
