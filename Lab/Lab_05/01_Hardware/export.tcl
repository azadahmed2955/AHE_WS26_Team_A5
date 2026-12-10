set root [file dirname [file normalize [info script]]]
open_bd_design [get_files system.bd]
validate_bd_design
save_bd_design
generate_target all [get_files system.bd]
set wrapper [make_wrapper -files [get_files system.bd] -top]
add_files -norecurse $wrapper
set_property top system_wrapper [current_fileset]
if {[llength [get_files -quiet *drc.xdc]] == 0} {add_files -fileset constrs_1 [file join $root drc.xdc]}
update_compile_order -fileset sources_1
launch_runs impl_1 -to_step write_bitstream -jobs 4
wait_on_run impl_1
if {[get_property PROGRESS [get_runs impl_1]] ne "100%"} {error "Implementation failed; inspect log"}
open_run impl_1
report_timing_summary -file [file join $root timing_summary.txt]
write_hw_platform -fixed -include_bit -force -file [file join $root system.xsa]
