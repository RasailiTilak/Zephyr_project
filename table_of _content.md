

⸻

Zephyr Learning Roadmap

From Ground Zero → Full Project (Nucleo-H743ZI)

Target board: Zephyr Project + NUCLEO-H743ZI

Target outcome:

“I can design, build, debug, and scale a real Zephyr-based embedded system — not just run samples.”

⸻

PART 0 — Mindset Shift (Very Important)

00. Why Zephyr feels hard if you come from MicroPython
	•	Why MicroPython felt easy
	•	Why Zephyr feels heavy
	•	What you gained with async in MicroPython
	•	What you lose and gain when moving to Zephyr
### Enter Micropython
    Problem 1 — Garbage Collection (GC)
     garbage:
        Memory that your program no longer use.
        def read():
            data=[1,2,3]
            return 42
    After the function call use , data has no name, no ference points it, you can nvever access it, so That Memory is garbage.
    
    How GC decides what to delete
    1. start from root.
        - global variable
        - stack variable
        - registers
    2. Follw all references
        - pointers
        - object links
    Mark everything reachable
    anything not marked =garbage,so free it


    * The hidden cost:
    - GC is Not Free.
    When GC runs, it must:
    - stop normal execution(often)
    - walk though memory
    - analyze references
    - free blocks
    => This takes time
    => That time is not predictable

###  Enter Zephyr
- concurrency with Guarantees

In MicroPython:
- "I trust the runtime to behave nicely"
In Zephyr:
- "i must descibe everything explicitly"


Concept     MicroPython async           Zephyr
Scheduler   Event loopRTOS              scheduler

Tasks       async def                   Threads / work
Waiting     await sleep()               k_sleep()

Memory      Dynamic + GC                Static / controlled

Timing      Best-effort                 Deterministic

Hardware    Wrapped                     Direct driver control



⸻

PART 1 — What a Zephyr Project Really Is (Not Code Yet)

01. What problem Zephyr was created to solve
	•	Why bare-metal + HAL stopped scaling
	•	Why RTOS became inevitable
	•	Why Zephyr is not just an RTOS

02. The 5 pillars of Zephyr (big picture)
	1.	Kernel
	2.	Device Drivers
	3.	Devicetree
	4.	Kconfig
	5.	Build system (west + CMake)

If you understand these 5, everything else becomes logical.

### Start with the real-world pain
- west
- CMake
- Kconfig
- Devicetree
- CONFIG_XXX
- .overlay files
- board folders
- drivers everywhere
* why zephyr look complex?
    - its not solving one problem, its solving many problem at once.
    - because systems must survive:
        - growth
        - hardware changes
        - long runtimes
        - multiple developers
* How does Zephyr organize all this complexity?
    - With five tightly connected pillars.
    * The Five Pillars of Zephyr(Core Model)
        - Pillar 1 - The Kernel
        - Pillar 2 - Device Drivers
        - Pillar 3 - Device Tree
        - Pillar 4 - Kconfig
        - Pillar 5 - Build System(West +CMake)
        - -----------------------------------        
        - Pillar 1 - The Kernel
            * what problem it solves
                - Multiple task run
                - Timing Must be predictable
                - One task must not block other
            * what the kernel actually does
                - Schedules threads
                - Handles timing
                - Switches context
                - Manages priorities
            Note: who runs now , and how long?
            * Does it already exist?
                ✅ YES — fully implemented, tested, production-grade
            * What do you do?
                •	Create threads
                •	Choose priorities
                •	Use kernel APIs (k_sleep, queues, etc.)

            🧠 Think: “I use the kernel, I don’t build it.”

        - Pillar 2 - Device Drivers
            * The pain without drivers
                - you write register code everywhere
                - Every project rewrites GPIO,UART, SPI logic
                - One bug appears in 10 places
            * why driver exist?
                - drivers are promises:
                    "If hardware exhists, this interface behaves the same"

             

            * Do drivers already exist?
                ✅ YES — for GPIO, UART, SPI, I2C, Ethernet, timers, etc.
             * What do you do?
                •	Use existing drivers
                •	Call standard APIs (GPIO, UART, etc.)

            🧠 Think: “Drivers are tools already built.”



        - Pillar 3 - Device Tree
            `This is most misunderstood part`
            * Real-world pain Without Devicetree
                - Pin numbers hardcoded in code
                - Board changes= rewrite code 
                - hardware knowledge mixed with logic
            * what Devicetree really is?
                - Devicetree answers only one question:
                    - "what hardware  exists, and how is it wired?"
            

            * Does Devicetree already exist?
                ✅ YES — your board already has one.

                Zephyr already knows:
                    •	which MCU you use
                    •	which LEDs exist
                    •	which UART is console
                    •	which pins are wired
                * What do you do?
                    •	Occasionally override or extend it using:
                    •	.overlay files

                🧠 Think: “I edit configuration, not rewrite hardware facts.”

        - Pillar 4 - Kconfig
            * The pain without configuration control
                - Firmware grows endlessly
                - RAM and Flash explode
                - Features sneak in silently 
            * why Kconfig exists
            - Embedded system have:
            - limited RAM
            - limited Flash
            - strict timing
            So Zephyr forces you to say: 
                "Yes, I want this"
                "No, I don't want that"
                At compile time
            * Does Kconfig exist?
                ✅ YES — thousands of options already defined
            * What do you do?
	            •	Enable/disable features in prj.conf
                ``` 
                CONFIG_GPIO=y
                CONFIG_LOG=y
                ```
               🧠 Think: “I select features, I don’t implement them.”


        - Pillar 5 - Build System(West +CMake)
            * Why this looks scary
                Because Zephyr is:
                    •	multi-repo
                    •	multi-board
                    •	multi-application

            * Why it exists

                You need:
                    •	reproducible builds
                    •	board separation
                    •	clean dependency tracking

                west:
                    •	manages repositories

                CMake:
                    •	generates correct builds per board
            * Does it exist?
                ✅ YES — completely
            * What do you do?
                •	Run west build
                •	Maybe add one line to CMakeLists.txt

                🧠 Think: “I drive the build, I don’t engineer it.”







1.6 How these five pillars fit together (very important)

    Let’s connect them logically:
        1.	Devicetree
            → describes hardware facts
        2.	Kconfig
            → selects which software exists
        3.	Drivers
            → implement hardware behavior
        4.	Kernel
            → schedules everything safely
        5.	Build system
            → ties it all into one binary

Nothing is random.
Nothing is optional in a real system.



*  what DO you actually write?

    This is the most important section.

    You write ONLY these 5 things:

    * 1️⃣ Application logic (main responsibility)
        •	Your main.c
        •	Your threads
        •	Your system behavior

    👉 This is where 80% of your effort goes

    * 2️⃣ Thread design
        •	What runs concurrently
        •	Priorities
        •	Timing
        (This replaces MicroPython async def)

    * 3️⃣ Configuration (prj.conf)
        •	Enable only what you need
        •	Control memory and features

    * 4️⃣ Small Devicetree overlays (sometimes)
        •	Change pin
        •	Add sensor
        •	Enable peripheral

    * 5️⃣ Project structure
        •	Organize code cleanly
        •	Separate services
        

⸻













PART 2 — Mapping Your MicroPython Knowledge to Zephyr

03. MicroPython async vs Zephyr kernel (mental bridge)
	•	async def → threads / work queues
	•	await → blocking vs non-blocking
	•	Event loop vs RTOS scheduler
	•	Why Zephyr does preemptive scheduling

04. Concurrency models compared
	•	Single loop + async
	•	Cooperative multitasking
	•	Preemptive multitasking (Zephyr)
	•	Where race conditions come from

This part makes Zephyr feel familiar instead of alien.

⸻








PART 3 — Hardware Abstraction (Why Zephyr Is Not HAL Hell)

05. Why Zephyr does NOT let you “just set a pin”
	•	Why hardcoding GPIO registers breaks projects
	•	Why portability matters even if you have one board

06. Devicetree from first principles
	•	What Devicetree really is
	•	Why it exists
	•	How it separates hardware facts from logic
	•	How Nucleo-H743ZI hardware is described

07. Drivers: the contract between hardware and code
	•	What a Zephyr driver guarantees
	•	Why apps never touch registers directly
	•	How this prevents future rewrites

⸻

PART 4 — Kernel Internals (The Heart of Zephyr)

08. What the Zephyr kernel actually does
	•	Scheduling
	•	Timing
	•	Context switching
	•	Why “real-time” is not marketing

09. Threads (the Zephyr version of async tasks)
	•	Thread lifecycle
	•	Stack allocation (very important!)
	•	Priorities (why numbers matter)

10. Timing: sleep, delays, and deadlines
	•	k_sleep() vs busy wait
	•	Tick vs tickless kernel
	•	Why timing is reliable here

⸻

PART 5 — Safe Communication (No More Shared-Variable Hell)

11. Why sharing variables breaks systems
	•	Real race condition examples
	•	Why they are hard to debug

12. Zephyr synchronization primitives
	•	Semaphores
	•	Mutexes
	•	Message queues
	•	FIFOs
	•	Event flags

This replaces your MicroPython await queue.get() mental model.

⸻

PART 6 — Build System (Why Zephyr Uses west + CMake)

13. Why “just Makefile” does not scale
	•	Multiple boards
	•	Multiple configs
	•	Multiple apps

14. west explained from first principles
	•	What west really manages
	•	Why Zephyr is not a single repo
	•	How projects are structured

15. CMake in Zephyr (only what you need)
	•	What CMake does
	•	What you should and should not touch
	•	How builds stay reproducible

⸻

PART 7 — Configuration (Why Kconfig Exists)

16. Why compile-time configuration matters
	•	RAM limits
	•	Flash limits
	•	Deterministic behavior

17. Kconfig explained simply
	•	What CONFIG_ really means
	•	How options affect generated code
	•	How Zephyr stays small

⸻

PART 8 — Peripherals on Nucleo-H743ZI (Practical Core)

18. GPIO (LEDs, buttons)
	•	From Devicetree → driver → app
	•	No register magic

19. UART (console, RS485)
	•	Console vs application UART
	•	Interrupt-driven IO

20. Timers, PWM, ADC
	•	Why drivers unify behavior
	•	How timing stays correct

⸻

PART 9 — Storage, Networking, and Real Services

21. Flash and filesystem
	•	Internal flash vs SD card
	•	Why filesystems are optional

22. Networking stack
	•	Ethernet on STM32
	•	Sockets vs callbacks
	•	Why Zephyr networking is heavy but powerful

⸻

PART 10 — Architecture for a Real Project (This Is Key)

23. How to structure a real Zephyr app
	•	App layer
	•	Service layer
	•	Driver usage
	•	No spaghetti code

24. Designing your project like a system
	•	Sensor service
	•	Communication service
	•	Control logic
	•	Logging

This is where your MicroPython experience shines.

⸻

PART 11 — Debugging & Reliability

25. Why embedded debugging is hard
	•	No printf safety
	•	Timing bugs

26. Zephyr tools that save your sanity
	•	Logging system
	•	Assertions
	•	Stack overflow detection
	•	Thread analysis

⸻

PART 12 — From Sample → Product

27. Turning samples into your own project
	•	What to copy
	•	What to delete
	•	What to never touch

28. Scaling the project safely
	•	Adding features without breaking timing
	•	Memory growth control

⸻

PART 13 — Final Capstone

29. Build a complete Zephyr-based system
	•	Multiple threads
	•	Sensors
	•	Communication
	•	Storage
	•	Clean shutdown
	•	Watchdog

⸻

How We Will Proceed (Important)
	•	We will not rush
	•	Every concept will start with WHY
	•	We will map everything to your MicroPython async experience
	•	We will touch hardware early, but correctly
	•	You will never copy code you don’t understand

⸻

Next step (tell me one number):

Which part do you want to start with?

I strongly recommend:
👉 Part 0 → Part 1 → Part 2
Because if the mental model is wrong, Zephyr always feels painful.

Say:

“Start with Part 0”

and we begin properly.