# 🔔 ESP32 Smart Calendar Reminder System

> A student-friendly IoT reminder device that syncs with Google Calendar to help manage daily tasks through visual LED notifications.

![WhatsApp Image 2025-12-20 at 7 02 39 PM](https://github.com/user-attachments/assets/feb77f48-77d4-4091-a4db-2679b510c16c)
(https://github.com/user-attachments/assets/a70dbab3-5f5d-4864-b274-a48f8de619d1)

## 💡 Why I Built This

As a student, I needed a simple, **always-visible reminder system** for my daily tasks and assignments. Traditional phone notifications are easy to ignore or dismiss, but a physical LED indicator sitting on my desk provides a constant visual cue that can't be swiped away.

**I've been using this daily for the past few days** and it's genuinely improved my task management! No more forgotten assignments or missed activities.

---

## 🎯 Real-World Use Cases

### How I Actually Use This Daily:

#### 📚 **Study Routine Enforcement**

```
Problem: Inconsistent study schedule
Solution: Calendar event "assignment" 7:00 PM - 9:00 PM daily

Result: LED turns ON at 7 PM → I sit down to study
        LED turns OFF at 9 PM → Study session complete!
        
✅ Now I study at the same time every day
✅ Built a consistent habit in just a few days
```

#### 📺 **Preventing Anime Procrastination**

```
Problem: Binge-watching anime, losing track of time
Solution: Set "sleeping" reminder for 11:00 PM

11:00 PM → LED lights up
           ↓
"Time to stop watching and sleep!"
           ↓
Press button when I actually stop
           
✅ Visual reminder I can't ignore like phone notifications
✅ Helps me not over-watch and procrastinate
✅ Better sleep schedule!
```

#### 🏏 **Coding Sessions**

```
Calendar: "cricket" 5:00 PM - 7:00 PM daily

5:00 PM → LED ON → Start coding practice!
7:00 PM → LED OFF → Session complete

✅ Consistent coding practice every day
✅ Build programming skills with discipline
✅ Track time spent on projects
```

#### 📋 **Assignment Deadlines**

```
Calendar: "ID_CARD" - Assignment due tomorrow 8:00 AM

Morning → LED ON → Don't forget assignment submission!
Press button when assignment submitted → LED OFF

✅ Never miss assignment deadlines
✅ Perfect for project submissions, exams
✅ Visual reminder for important due dates
```

### 🎨 Creative Ways You Can Use This:

The beauty of this device? **You customize it for YOUR life:**

| Your Niche               | How to Use It                                         | Calendar Keyword |
| ------------------------ | ----------------------------------------------------- | ---------------- |
| **Developer/Programmer** | Coding sprints, debugging sessions, code reviews      | "cricket"        |
| **Student**              | Study blocks, assignment deadlines, exam prep         | "assignment"     |
| **Content Creator**      | Video editing sessions, upload deadlines              | "sleeping"       |
| **Professional**         | Meeting prep, project deadlines, document submissions | "ID_CARD"        |
| **Freelancer**           | Client call reminders, deliverable deadlines          | "ID_CARD"        |
| **Designer**             | Design sessions, client presentation reminders        | "cricket"        |

### 💭 The Key Insight:

> **Phone notifications** = Easy to dismiss, swipe away, ignore
>
> **Physical LED on desk** = Always visible, can't be dismissed until you take action
>
> That's why this works better for building habits and staying accountable!

---

## ✨ Key Features

* 📅 **Google Calendar Integration** - Automatically syncs with your calendar every 10 seconds
* 💡 **Visual Reminders** - Individual LEDs for different task categories
* ⏰ **Smart Dual Shutoff**:

  * **Manual Mode**: Press button when you complete task early
  * **Auto Mode**: LED turns off automatically when event time ends
* 🔄 **Real-time Sync** - Continuously checks calendar for active events
* 🎯 **Student-Focused** - Perfect for coding sessions, assignments, sleep schedule, and important reminders
* 🔮 **Future Ready** - Planning to add buzzer alerts for critical tasks

## 🎬 How It Works

### The Magic Behind It:

```
┌─────────────────┐
│ Google Calendar │ ← You create events with keywords
└────────┬────────┘
         │ (HTTPS)
         ↓
┌─────────────────┐
│  Google Script  │ ← Checks for current events
└────────┬────────┘
         │ (Every 10 sec)
         ↓
┌─────────────────┐
│     ESP32       │ ← Turns LED ON/OFF
└────────┬────────┘
         ↓
    💡 LED Lights!
```

### Real-Life Example:

**Scenario: Assignment Due**

```
📅 Calendar Event: "Complete Math assignment"
⏰ Time: 2:00 PM - 4:00 PM
🏷️ Keyword: "assignment"

Timeline:
├─ 2:00 PM → 💡 LED 2 (Assignment) turns ON
├─ 2:45 PM → ✋ You finish assignment, press button
├─ 2:45 PM → 💡 LED turns OFF immediately
└─ Done! ✅

Alternative Timeline:
├─ 2:00 PM → 💡 LED 2 turns ON
├─ 3:30 PM → 😴 You forget about it, keep studying
├─ 4:00 PM → ⏰ Event time ends in calendar
└─ 4:00 PM → 💡 LED automatically turns OFF
```

## 🛠️ Hardware Requirements

| Component               | Quantity  | Notes                                                                                                       |
| ----------------------- | --------- | ----------------------------------------------------------------------------------------------------------- |
| ESP32 Development Board | 1         | Any variant (DevKit, NodeMCU)                                                                               |
| LEDs                    | 4         | Any color (5mm recommended)                                                                                 |
| Push Buttons            | 4         | Tactile push buttons                                                                                        |
| Resistors               | 4         | **350Ω recommended**<br>⚠️ I used 300Ω - LEDs are too bright!<br>💡 Use **350Ω for comfortable brightness** |
| Breadboard              | 1         | Small breadboard works fine<br>💡 **Tip:** Larger breadboard = less messy, no extra jumpers needed!         |
| Jumper Wires            | As needed | Male-to-Male, Male-to-Female, Female-to-Female                                                              |
| USB-C Cable             | 1         | For power & programming                                                                                     |

### 📝 My Build Notes:

* Built this in **1 day** with available components
* **Small breadboard** works but messy
* **300Ω resistors** too bright; 350Ω recommended
* **USB-C cable** required

## 📌 Pin Configuration

| Task Type     | LED Pin | Button Pin | Description                |
| ------------- | ------- | ---------- | -------------------------- |
| 🏏 Coding     | GPIO 2  | GPIO 25    | Coding Practice & Projects |
| 📝 Assignment | GPIO 21 | GPIO 33    | Homework & Study           |
| 😴 Sleeping   | GPIO 27 | GPIO 32    | Sleep Schedule             |
| 📋 Deadline   | GPIO 26 | GPIO 19    | Important Submissions      |

## 🚀 Setup Guide

Follow steps for **Google Calendar & Apps Script** and **ESP32 configuration**. Ensure correct WiFi credentials and Script ID.

## 🔮 Future Enhancements

* 🔊 **Buzzer alarms**
* 📱 Add events from anywhere
* 🎨 RGB LED effects
* 🔧 Permanent PCB build
* 🔋 Battery operation
* 📊 Analytics dashboard

## 🐛 Troubleshooting

* LED not ON → Check keyword, calendar, WiFi
* LED stays ON → Press button, verify event end time
* Wrong LED → Check pins and keywords
* ESP32 can't connect → Verify Script URL and access

## 📊 Specs

**Software:** Arduino IDE, C++, Google Apps Script, HTTPS

**Hardware:** ESP32, 4 LEDs, 4 buttons, resistors, breadboard

**Performance:** 10s calendar check, <50ms button response, auto-shutoff 2s

## 🎓 Learning Journey

* ESP32 WiFi and HTTPS
* Google Apps Script APIs
* Hardware interfacing and state machine design
* Task management and productivity improvements

## 📁 Repo Structure

```
esp32-calendar-led/
├── rem.ino
├── script.js
├── README.md
├── .gitignore
└── images/
    ├── device-photo.jpg
    ├── circuit.jpg
    └── working.jpg
```

## 🤝 Contributing

* Report bugs, suggest features, submit PRs, improve documentation

## 📜 License

MIT License - Free to use, modify, and distribute

## 🙏 Acknowledgments

* Andreas Spiess & Daniel Willi (ESP8266 version)
* Arduino IDE, ESP32 Core, Google Apps Script
* Inspiration: Better student time management

## 📞 Contact

**Saugato Jha**

* GitHub: [@Saugatojha](https://github.com/Saugatojha)
* Project: [esp32-calendar-led](https://github.com/Saugatojha/esp32-calendar-led)
