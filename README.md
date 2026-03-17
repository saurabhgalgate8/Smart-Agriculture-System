🌱 Smart Agriculture System

A Smart Agriculture System built using embedded systems and IoT to monitor environmental conditions and automate irrigation. The system allows farmers to track real-time data and control irrigation remotely using a mobile application.

🚀 Features

📊 Real-time monitoring of:

Temperature

Humidity

Soil Moisture

📱 Mobile monitoring using Blynk IoT

📈 Dashboard with gauges/meters for live data visualization

⚙️ Dual Mode Irrigation Control:

Auto Mode → Motor ON/OFF based on soil moisture threshold

Manual Mode → User controls motor via mobile app

🔄 Easy switching between Auto and Manual modes

🛠️ Technical Details

Language: Embedded C

Microcontroller: (add your MCU here — PIC / Arduino / etc.)

Sensors:

Soil Moisture Sensor

Temperature & Humidity Sensor

Peripherals Used:

ADC (Analog to Digital Conversion)

GPIO (Motor control via relay)

UART / I2C communication

Connectivity:

Wi-Fi module for IoT communication

📡 System Architecture
Sensors → Microcontroller → Wi-Fi Module → Blynk Cloud → Mobile App
                     ↓
                  Relay → Motor (Pump)
📲 How It Works

Sensors collect environmental data

Microcontroller processes data using ADC

Data is sent to Blynk IoT cloud via Wi-Fi

User views data on mobile dashboard

Motor control:

Auto: Based on moisture threshold

Manual: Controlled via app button

🎯 Outcome

Reduced water wastage

Automated irrigation system

Remote monitoring and control

Practical implementation of IoT + Embedded Systems

🔮 Future Improvements

Add SMS/notification alerts

Data logging & analytics

Solar-powered system

AI-based irrigation prediction

📷 Project Demo (Optional)

Add images or screenshots of your Blynk dashboard here

🤝 Contribution

Feel free to fork, improve, and contribute!
