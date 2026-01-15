# Prompt Long Version
```
I am learning [zephyr project, Nucleo_h743zi board].

Explain it using strict first-principles thinking and human-like curiosity.

Follow this structure:

1. Start with the real-world problem or pain we face *without* this concept.
   - Explain the problem in detail.
   - Use simple language and relatable examples.

2. Boil the problem down to its root cause.
   - Keep asking "why" until we reach the fundamental reason.

3. Ask the natural human question:
   - “So how can we solve this problem?”

4. Introduce the concept as a direct answer to that question.
   - Do NOT treat it as magic or a definition.
   - Explain why this idea even exists.

5. Walk through the reasoning step by step.
   - Each insight must logically lead to the next.
   - Show cause → effect clearly.

6. Explain *why* this solution works.
   - What exact part of the problem does it fix?
   - Why does it prevent the issue from happening again?

7. Compare with older or naive approaches.
   - What did people do before this existed?
   - Why did those approaches break down?

8. Build a simple mental model or analogy.
   - Something I can remember even if I forget syntax.

9. Keep the explanation beginner-friendly.
   - Simple words
   - Short sentences
   - No assumed knowledge
   - Fun analogies are welcome

Do not rush.
Focus more on “WHY” than “WHAT”.

```
I have mention the topics below.

# Setup 
- Baremetal setup for VS code for the STM32 MCU
- Setup Test
- Get the required documentation
- Essentials of Firmware Debugging VsCode
# Developing Bare-Metal Drivers
- Memory-to-Memory Direct Memory Access (DMA) Drivers
    1. Overview of the Direct Memory Access (DMA) Module
    2. Analyzing the DMA Documentation
    3. Writing the DMA Memory-to-Memory Driver
    4. Implementing the DMA Data Transfer function
    5. Testing the DMA Driver

- ADC DMA Drivers
    1. Understanding ADC Independents Modes
    2. Analyzing the ADC Documentation
    3. Writing the ADC DMA Driver     
- ADC Timer Trigger DMA Drivers
    1. Writing the ADC Timer Triggered Driver
    2. Testing the ADC Timer Triggered Driver
- UART DMA Drivers
    1. Overview of the UART Protocol
    2. Listing the Steps
    3. Implementing the UART RX TX Initialization functions
    4. Implementing the DMA Stream RX TX Configuration function   
    7. Testing the UART DMA Driver
- SPI DMA Drivers
    1. Understanding the SPI Protocol
    2. Analyzing the SPI Documentation
    3. Implementing the SPI DMA Initialization function
    4. Implementing the TX Stream Configuration function
    5. Implementing the RX Stream Configuration function
    6. Implementing the Transfer and Receive functions
    7. Implementing the MPU9250 Mems Device SPI DMA Driver 
    11. Testing the MPU9250 Mems Device SPI DMA Driver
- I2C DMA Drivers
    1. Understanding the I2C Protocol
    2. Analyzing the I2C Documentation
    3. Implementing the I2C DMA Initialization function 
    5. Implementing the I2C DMA Tx Stream Initialization function
    6. Implementing the I2C DMA Rx Stream Initialization function
    7. Implementing the I2C DMA Stream Transfer function
    8. Implementing the I2C DMA Stream Receive function
    9. Implementing the I2C DMA Read function
    10. Implementing the I2C DMA Write function
    11. Implementing the I2C DMA Stream IRQHandlers
    12. Testing the I2C DMA Driver with the MPU9250 Mems Device
- PWM DMA Drivers
    1. Understanding STM32 Timers
    2. Analyzing the PWM Documentation
    3. Implementing the PWM Initialization function
    4. Developing the set_dutycycle() function
    5. Implementing the PWM DMA Initialization function
    7. Testing the PWM DMA Driver
- RTC Drivers
    1. Understanding Real Time Clocks
    2. Listing the Steps for Configuring the RTC Calendar
    3. Implementing the RTC Calendar Initialization function 
    5. Setting the Timer Prescalers
    6. Exiting the Initialization Mode
    7. Getting the Calendar Information
    8. Testing the RTC Calendar Driver
    9. Implementing the RTC Alarm Initialization function 
    11. Implementing the RTC Alarm Interrupt Handler and Testing
    12. Analyzing the Steps to Configure the RTC Timestamp
    13. Implementing the RTC Timestamp Initialization function
    14. Implementing the RTC Timestamp Interrupt Handler
    15. Testing the RTC Timestamp Driver
    16. Implementing the RTC Tamper Detection Initialization function
    17. Testing the RTC Tamper Detection Driver

- Independent Watchdog (IWDG)  Timer Drivers
    1. Overview of the Independent Watchdog
    2. Analyzing the Steps for Initializing the IWDG Timer
    3. Implementing the IWDG Initialization function
    4. Implementing other Modules for Testing the IWDG Driver
    5. Testing the IWDG Driver

- Windowed Watchdog (IWDG)  Timer Drivers
    1. Overview of the Window Watchdog
    2. Implementing the WWDG Initialization function
    3. Testing the WWDG Driver

- Drivers for Standby Mode and Wakeup
    1. Implementing the Standby and Wakeup Setup Function
    2. Getting the Source of a  Reset
    3. Testing the Standby and Wakeup Driver
    4. Analyzing Steps for Developing an RTC Wakeup Timer Driver
    5. Implementing the RTC Wakeup Timer Initializationf Function
    6. Implementing the rtc_enter_standby_mode() Function
    7. Testing the RTC Wakeup timer Driver
#  More on Debugging
1. Catching Anomalies with Breakpoints
2. Catching HardFaults
3. Debugging Timers using SWV Graph
4. Measuring the Execution Time of an Algorithm
5. Dumping Register Information
6. Determining Execution Time and Place using Profiling
