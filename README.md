# hjb_fpgaHCB Controller – Vitis HLS Project
<img width="1920" height="1080" alt="Screenshot (538)" src="https://github.com/user-attachments/assets/565ea660-7229-4d5d-85c1-ed58e546b437" />


This repository contains the implementation of a custom HCB Controller block designed and synthesized using AMD Vitis HLS 2025.1. The controller is implemented in C/C++ and exported as a reusable IP core for integration into Vivado block designs.

1. Project Overview

The HCB Controller is a floating-point control block that computes a control output based on:

Sensor input

Target value

Proportional, Integral, Derivative gains

Internal control law (HCB equation)

This controller is intended for FPGA-based real-time systems that require tunable control loops.

2. File Structure
hcb_controller/
│
├── hcbcontroler.cpp        # HLS source code (top function)
├── test_hcb.cpp            # C/RTL testbench
├── hls_config.cfg          # HLS configuration file
│
├── hls/
│   ├── csim/               # C simulation results
│   ├── syn/                # HLS C synthesis results
│   ├── impl/               # Vivado implementation results (post-synthesis + post-implementation)
│   │   └── ip/             # Exported IP files
│   │       ├── component.xml
│   │       ├── *.vhd / *.v files
│   │       ├── xilinx_com_hls_hcbcontroler_1_0.zip
│   │       └── misc/
│   └── reports/            # Timing, resource, and summary reports
│
└── vitis-comp.json         # Vitis component metadata

3. Top Function Definition

The HLS top function is:

void hcb_controller(float sensor_in,
                    float target,
                    float kp,
                    float ki,
                    float kd,
                    float *control_out);


The HLS configuration explicitly sets:

syn.top = hcb_controller


This ensures the function is synthesized as the hardware entry point.

4. Running the HLS Flow

The project was successfully processed through the following stages:

4.1 C Simulation (csim)

Validates functional correctness using test_hcb.cpp.

4.2 C Synthesis (csyn)

Generates RTL (VHDL/Verilog) based on the C/C++ description.

4.3 Implementation (Vivado)

Runs:

Synthesis

Placement and Routing

Timing analysis

Final implementation achieved timing closure with slack > 2 ns.

5. Exported IP Core

After implementation, Vitis HLS created the IP at:

hls/impl/ip/


Key output files:

component.xml

RTL files (.vhd, .v)

Packaged IP archive:

xilinx_com_hls_hcbcontroler_1_0.zip


This .zip file is the recommended way to import the IP into Vivado.

6. Importing IP into Vivado

In Vivado:

Open Tools → Settings → IP → Repository

Click Add Repository

Select the folder:

hls/impl/ip/


Vivado will automatically detect and index the IP.

The block appears under:

Project Manager → IP Catalog → HLS → hcbcontroler


You can now drag it into a Block Design.

7. Usage in Block Design

After importing, the block exposes:

ap_clk – clock

ap_rst – reset

ap_ctrl – start/done interface

sensor_in – input float

target – input float

kp, ki, kd – input float

control_out – output float

These ports can be connected to AXI-Stream, AXI-Lite, or custom logic depending on your system architecture.

8. License

This project uses the default license of Vitis HLS the user owns. Generated IP follows the Vivado/Vitis usage terms.
