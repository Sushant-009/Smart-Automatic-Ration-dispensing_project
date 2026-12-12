# Smart-Automatic-Ration-dispensing_project
The Smart Ration Dispensing System is an IoT-based project that automates the distribution of rice, wheat, and pulses using ESP32, fingerprint authentication, servo motors, and a load cell. It ensures secure access, accurate weight measurement, controlled dispensing, and reduces manual errors and ration fraud.


# Smart Ration Dispensing System (IoT Based)

## 📌 Project Overview
The Smart Ration Dispensing System is an IoT-based automated solution designed to modernize the Public Distribution System (PDS). It automates the distribution of essential food grains such as rice, wheat, and pulses using biometric authentication and an intelligent weight measurement mechanism.

The system uses an ESP32 microcontroller, an R307S fingerprint sensor, servo motors, an HX711 load cell amplifier, and an LCD display to provide secure authentication, controlled grain dispensing, and accurate weight measurement. It also incorporates a vendor approval mechanism to ensure authorized ration distribution.

## 🎯 Objectives
- Automate the traditional ration distribution process.
- Provide secure beneficiary identification using fingerprint authentication.
- Ensure accurate measurement of dispensed food grains.
- Control the distribution of rice, wheat, and pulses independently.
- Reduce manual errors and unauthorized ration distribution.
- Improve transparency and efficiency in the Public Distribution System.

## 🛠️ Hardware Components
- ESP32 DevKit V1 Microcontroller
- R307S Fingerprint Sensor
- 16×2 I2C LCD Display
- 3 × SG90 Servo Motors
- HX711 Load Cell Amplifier
- 1 kg Load Cell
- Power Supply
- Connecting Wires

## ⚙️ Working Principle
1. **Fingerprint Authentication:** The beneficiary places their finger on the fingerprint sensor for identity verification.
2. **Authorization:** The ESP32 processes the authentication result and checks the vendor approval status.
3. **Ration Selection:** The required food grain (rice, wheat, or pulses) is selected.
4. **Quantity Calculation:** The eligible ration quantity is determined based on the beneficiary's family details.
5. **Automatic Dispensing:** The corresponding servo motor controls the dispensing gate.
6. **Weight Measurement:** The load cell measures the dispensed quantity through the HX711 module.
7. **Automatic Stopping:** The servo motor closes the gate when the required quantity is reached.
8. **LCD Display:** The display provides authentication status, ration information, and dispensing weight.

## ✨ Key Features
- Fingerprint-based biometric authentication.
- Automatic dispensing of rice, wheat, and pulses.
- Real-time weight measurement.
- ESP32-based intelligent control.
- Vendor approval mechanism.
- Independent servo motor control for each grain.
- LCD-based status monitoring.
- Improved accuracy and reduced manual intervention.

## 💻 Technologies Used
- Embedded C / C++
- Arduino IDE
- ESP32 Microcontroller
- IoT Technology
- Fingerprint Authentication
- Sensor Interfacing
- Embedded System Design

## 🔮 Future Enhancements
- Cloud-based beneficiary database.
- Mobile application integration.
- GSM-based SMS notifications.
- Online ration distribution monitoring.
- Digital transaction history.
- Government portal integration.

## 🏁 Conclusion
The Smart Ration Dispensing System demonstrates how IoT and embedded technologies can improve traditional ration distribution. By combining biometric authentication, automated dispensing, and weight measurement, the project aims to make the Public Distribution System more secure, transparent, accurate, and efficient.
