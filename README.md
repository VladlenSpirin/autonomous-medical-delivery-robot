# Autonomous Medical Delivery Robot (Top-Rated Project — EDSGN 100)

**Author:** Vladlen Spirin  
**Institution:** Penn State Erie, The Behrend College  
**Major:** Mechanical Engineering (First-Year, Fall Semester)  
**Course:** EDSGN 100 — Introduction to Engineering Design (Section 002, Team S2G3)  
**Recognition:** Top-rated project in the EDSGN 100 course — **55 points out of 50 (110%)**    

## Overview

This repository documents the end-to-end engineering design, 3D CAD modeling, additive manufacturing (3D printing), hardware debugging, and embedded C++ firmware development of an **Autonomous Medical Delivery Robot**. Designed to transport medications reliably across clinical corridors, the prototype navigates complex S-curve paths using infrared line tracking and executes autonomous collision avoidance via ultrasonic sensing.

<p align="center">
  <img src="images/robot_with_arm_prototype.png" width="520" alt="Autonomous Medical Delivery Robot Prototype with 3D-Printed Manipulator">
</p>

## Competition Run Demo

Click the preview below to watch the robot operate **100% autonomously (zero remote or manual control)** — continuously reading its 3-sensor IR array to self-correct its trajectory through sharp S-curves and execute autonomous obstacle-stop braking at the finish line:

<p align="center">
  <a href="https://youtube.com/shorts/bjVqW7zgaI4" target="_blank">
    <img src="images/competition_video_preview.png" width="460" alt="Watch Competition Run Video">
  </a>
</p>

## Key Engineering Contributions & Hardware Debugging

* **Mechanical Design & 3D Printing (`cad_models/3d_printing_stl`):** Modeled and 3D-printed 15 custom structural and kinematic components in **Autodesk Inventor**, including custom wheel hubs, axles, chassis brackets, and a multi-link articulated manipulator arm with dual grippers (`S2G3_Arm_Assembly.stl`).
* **Electrical Integration & Schematic Debugging (`images/wiring_guide_full.png`):** Identified and resolved a critical pin-mapping discrepancy in the initial reference wiring diagram for the **SparkFun RedBoard** and dual motor driver (`TB6612FNG`), aligning physical hardware connections (`D3–D9` and `A0–A2`) with the embedded control logic.
* **Embedded Firmware & Sensor Calibration (`firmware/medical_delivery_robot.ino`):** Tuned infrared sensor mounting height (**1–2 mm** optimal clearance based on empirical analog reflectance curves) and calibrated differential drive motor speeds (`SPEED = 65`, `EXTRA = 20`, `LINETHRESHOLD = 400`) to eliminate overshooting on sharp S-turns.

## System Architecture & Prototype Gallery

| **Physical Prototype (Front Sensor Array)** | **Electrical Wiring Schematic** |
| :---: | :---: |
| <img src="images/robot_prototype_front.png" width="380" alt="Front View with 3 IR Sensors"> | <img src="images/wiring_guide_full.png" width="420" alt="Full Electrical Wiring Guide"> |
| **Full 3D CAD Assembly (Autodesk Inventor)** | **IR Sensor Height Calibration Curve** |
| <img src="images/cad_full_prototype.png" width="400" alt="Autodesk Inventor CAD Assembly"> | <img src="images/ir_sensor_calibration.png" width="400" alt="IR Reflectance Calibration"> |

## Hardware Pinout & Specifications

| Subsystem | Component | RedBoard Pin(s) | Key Specifications & Notes |
| :--- | :--- | :--- | :--- |
| **Microcontroller** | SparkFun RedBoard | — | ATmega328P, 5V logic, dual power isolation |
| **Motor Driver** | Dual H-Bridge (`TB6612FNG`) | `D3, D4, D5, D6, D7, D8, D9` | PWM speed control (`PWMA` on D3, `PWMB` on D9) + `STBY` on D6 |
| **Line Tracking** | 3× Analog IR Sensors (`QRE1113`) | `A0` (L), `A1` (C), `A2` (R) | 1–2 mm ground clearance; threshold `< 400` (white) / `> 400` (black) |
| **Drive Motors** | 2× DC Gear Motors | Motor A / B Outputs | Powered by dedicated 9V supply; 2+ hours continuous runtime |
| **Chassis & Arm** | Custom 3D-Printed PLA + Frame | — | Total prototype weight: `3.65 lbs`; total BOM cost: `$270.51` |

## Repository Structure

| Directory | Contents |
| :--- | :--- |
| **`firmware/`** | Embedded Arduino/C++ control sketch (`medical_delivery_robot.ino`) implementing state-machine line tracking, differential cornering, and finish-line stop logic. |
| **`cad_models/`** | Master Autodesk Inventor assembly (`medical_delivery_robot_assembly.iam` & `.pdf`), 10 native `.ipt`/`.pdf` subsystem models in `inventor_parts/`, and 15 production `.stl` files in `3d_printing_stl/`. |
| **`docs/`** | Complete Technical Design Report (`EDSGN100_Medical_Delivery_Robot_Report.pdf`) and Final Project Presentation (`S2G3_Medical_Delivery_Robot_Presentation.pdf`). |
| **`images/`** | High-resolution prototype photos, electrical wiring diagram, CAD renders, and empirical sensor calibration plots. |

## License & Copyright

Copyright © 2026 Vladlen Spirin. All CAD models, STL files, firmware, and engineering documentation in this repository are the original intellectual property of the author, created as part of Mechanical Engineering coursework at Penn State Erie, The Behrend College.
