//Smart Wrist Band//

//Fall Detection • Health Monitoring • Telegram Alerts//

//Overview:

-->A wearable IoT-based smart wrist band designed to monitor human safety and health in real time and send alerts automatically during abnormal events.

-->The system integrates sensor data, cloud dashboards (Blynk), and instant messaging (Telegram bot) to reduce human dependency during emergencies.

//Features:

-->Fall detection using motion patterns

-->Temperature and pulse monitoring

-->Real-time dashboard using Blynk

-->Instant alert delivery via Telegram Bot

-->Designed for elderly and remote monitoring use cases

//Hardware Used:

-->ESP32

-->MPU6050 (accelerometer + gyroscope)

-->Temperature sensor (DHT / equivalent)

//Software Stack:

-->Arduino framework (ESP32)

-->Blynk IoT platform

-->Telegram Bot API

//System Architecture

-->Sensors continuously stream data to ESP32

//ESP32:

-->Analyzes motion and vitals

-->Pushes live data to Blynk

-->On detecting abnormal events:

-->Sends instant Telegram alerts

-->Logs event data

//Why This Project Matters//

//Most wearable safety systems:

-->depend on manual interaction

-->fail during panic situations

-->This project focuses on automatic decision-making and instant notification, aligning with real-world emergency response needs.

//Limitations & Challenges:

-->False positives during sudden hand movements

-->Battery optimization needed for long-term usage

-->Network dependency for alerts

//Key Learnings:

-->Sensor fusion is critical for reliable fall detection

-->Real-time alerts are more impactful than dashboards alone

-->IoT systems must prioritize fail-safe behavior

//Future Improvements:

-->AI-based activity classification

-->Local data logging when internet fails
