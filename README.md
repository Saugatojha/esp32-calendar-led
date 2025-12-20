# 🔔 ESP32 Smart Calendar Reminder System

> A student-friendly IoT reminder device that syncs with Google Calendar to help manage daily tasks through visual LED notifications.

![WhatsApp Image 2025-12-20 at 7 02 39 PM](https://github.com/user-attachments/assets/a70dbab3-5f5d-4864-b274-a48f8de619d1)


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

| Your Niche | How to Use It | Calendar Keyword |
|------------|---------------|------------------|
| **Developer/Programmer** | Coding sprints, debugging sessions, code reviews | "cricket" |
| **Student** | Study blocks, assignment deadlines, exam prep | "assignment" |
| **Content Creator** | Video editing sessions, upload deadlines | "sleeping" |
| **Professional** | Meeting prep, project deadlines, document submissions | "ID_CARD" |
| **Freelancer** | Client call reminders, deliverable deadlines | "ID_CARD" |
| **Designer** | Design sessions, client presentation reminders | "cricket" |

### 💭 The Key Insight:

> **Phone notifications** = Easy to dismiss, swipe away, ignore
> 
> **Physical LED on desk** = Always visible, can't be dismissed until you take action
>
> That's why this works better for building habits and staying accountable!

---

## ✨ Key Features

- 📅 **Google Calendar Integration** - Automatically syncs with your calendar every 10 seconds
- 💡 **Visual Reminders** - Individual LEDs for different task categories
- ⏰ **Smart Dual Shutoff**:
  - **Manual Mode**: Press button when you complete task early
  - **Auto Mode**: LED turns off automatically when event time ends
- 🔄 **Real-time Sync** - Continuously checks calendar for active events
- 🎯 **Student-Focused** - Perfect for coding sessions, assignments, sleep schedule, and important reminders
- 🔮 **Future Ready** - Planning to add buzzer alerts for critical tasks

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

| Component | Quantity | Notes |
|-----------|----------|-------|
| ESP32 Development Board | 1 | Any variant (DevKit, NodeMCU) |
| LEDs | 4 | Any color (5mm recommended) |
| Push Buttons | 4 | Tactile push buttons |
| Resistors | 4 | **350Ω recommended**<br>⚠️ I used 300Ω - LEDs are too bright!<br>💡 Use **350Ω for comfortable brightness** |
| Breadboard | 1 | Small breadboard works fine<br>💡 **Tip:** Larger breadboard = less messy, no extra jumpers needed!<br>📝 I'm planning to get a bigger one |
| Jumper Wires | As needed | Male-to-Male, Male-to-Female, Female-to-Female<br>(Depends on your breadboard size) |
| USB-C Cable | 1 | For power & programming |

### 📝 My Build Notes:
- Built this in **1 day** with what I had available
- Used **small breadboard** (bit messy with wires, but works!)
- **300Ω resistors** make LEDs too bright for desk use
- **Larger breadboard recommended** - cleaner setup, fewer jumper wires
- Make sure your USB cable is **USB-C** (most modern ESP32 boards)

## 📌 Pin Configuration

| Task Type | LED Pin | Button Pin | Description |
|-----------|---------|------------|-------------|
| 🏏 Coding | GPIO 2 | GPIO 25 | Coding Practice & Projects |
| 📝 Assignment | GPIO 21 | GPIO 33 | Homework & Study |
| 😴 Sleeping | GPIO 27 | GPIO 32 | Sleep Schedule |
| 📋 Deadline | GPIO 26 | GPIO 19 | Important Submissions |

## 🚀 Complete Setup Guide

### Part 1: Google Calendar & Apps Script

#### Step 1: Create Your Reminder Calendar

1. Open [Google Calendar](https://calendar.google.com)
2. Click **"+"** next to "Other calendars"
3. Select **"Create new calendar"**
4. Name it: `reminder` (exact name, lowercase!)
5. Click **"Create calendar"**

#### Step 2: Deploy Google Apps Script

1. Go to [script.google.com](https://script.google.com)
2. Click **"New Project"**
3. Delete default code and paste this:

```javascript
function doGet(){
  return ContentService.createTextOutput(GetEvents());
}

function GetEvents(){
  // Get calendar named 'reminder'
  var Cal = CalendarApp.getCalendarsByName('reminder')[0];
  
  // Check for events happening RIGHT NOW
  var Now = new Date();
  var Later = new Date();
  Later.setSeconds(Now.getSeconds() + 1);
  
  // Fetch active events
  var events = Cal.getEvents(Now, Later);
  
  // Build response string with event titles
  str = "";
  for (var i = 0; i < events.length; i++){
    str += events[i].getTitle() + '_' ;
  }
  
  // Remove trailing underscore
  str = str.substring(0, str.length - 1);
  return str;
}
```

4. Click **"Save"** (name it "Calendar Reminder API")
5. Click **"Deploy"** → **"New deployment"**
6. Settings:
   - Type: **"Web app"**
   - Execute as: **"Me"**
   - Who has access: **"Anyone"**
7. Click **"Deploy"**
8. **Copy the Web App URL** (looks like: `https://script.google.com/macros/s/AKfy...`)

### Part 2: ESP32 Setup

#### Step 3: Configure Arduino IDE

1. Open Arduino IDE
2. Install ESP32 board support:
   - Go to `File → Preferences`
   - Add to "Additional Board Manager URLs":
     ```
     https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
     ```
   - Go to `Tools → Board → Board Manager`
   - Search "ESP32" and install

3. Select your board:
   - `Tools → Board → ESP32 Arduino → ESP32 Dev Module`

#### Step 4: Update Code Credentials

Open the code and update these lines:

```cpp
// Your WiFi credentials
const char* ssid = "YOUR_WIFI_NAME";          // Change this!
const char* password = "YOUR_WIFI_PASSWORD";   // Change this!

// Your Google Script ID (from URL)
const char* GScriptId = "YOUR_SCRIPT_ID_HERE"; // Change this!
```

**Finding Script ID:**
From URL: `https://script.google.com/macros/s/AKfycbzZ0vizBiy.../exec`  
Script ID is: `AKfycbzZ0vizBiy...` (the part between `/s/` and `/exec`)

#### Step 5: Upload to ESP32

1. Connect ESP32 via USB
2. Select COM Port: `Tools → Port → COM#`
3. Click **Upload** button (➜)
4. Wait for "Done uploading"
5. Open Serial Monitor: `Tools → Serial Monitor` (115200 baud)

### Part 3: Hardware Assembly

#### Step 6: Build the Circuit

**Basic Connections:**

**For Each LED (×4):**
```
ESP32 GPIO Pin → 300Ω Resistor → LED Long Leg (+)
LED Short Leg (-) → GND
```

**For Each Button (×4):**
```
ESP32 GPIO Pin → One side of Button
Other side of Button → GND
(ESP32 uses internal pullup resistor)
```

**Power:**
```
ESP32 USB-C Port → USB-C Cable → Computer/Power Adapter
```

### 💡 Assembly Tips:
- **Small breadboard works** but can get messy with wires (like mine!)
- **Larger breadboard** = cleaner layout, easier troubleshooting
- Color-code your wires for easier debugging
- Test each LED individually before connecting all

## 📅 Using the System Daily

### Creating Reminder Events:

Add events to your `reminder` calendar with these exact keywords in the title:

| Keyword | When to Use | Example Event Titles |
|---------|-------------|---------------------|
| **cricket** | Coding sessions, development work | "cricket practice coding algorithms"<br>"cricket - Build portfolio website" |
| **assignment** | Homework, study, project work | "Complete Math assignment"<br>"Physics assignment due" |
| **sleeping** | Sleep reminders, bedtime | "Sleep time"<br>"Stop watching anime - sleeping" |
| **ID_CARD** | Important deadlines, submissions | "ID_CARD - Submit project report"<br>"ID_CARD - Assignment deadline today" |

### Important Event Creation Tips:

✅ **Keyword MUST be in event title**  
✅ **Set both start AND end time**  
✅ **Add to 'reminder' calendar only**  
❌ Don't use multiple keywords in one event  

### Example Events:

```
Event 1:
Title: "cricket - Coding practice LeetCode"
Calendar: reminder
Time: 5:00 PM - 7:00 PM
Result: LED 1 (GPIO 2) turns ON at 5:00 PM

Event 2:
Title: "Complete assignment before deadline"
Calendar: reminder  
Time: 2:00 PM - 4:00 PM
Result: LED 2 (GPIO 21) turns ON at 2:00 PM

Event 3:
Title: "ID_CARD - Submit final project"
Calendar: reminder
Time: 9:00 AM - 9:30 AM
Result: LED 4 (GPIO 26) turns ON at 9:00 AM
```

### Daily Workflow:

```
Morning (8:00 AM):
├─ Plan your day
├─ Add events to Google Calendar
└─ Include keywords in event titles

During Day:
├─ LED turns ON when event starts
├─ Visual reminder on your desk
├─ Complete task → Press button → LED OFF
└─ Or wait for auto-off when time ends

Evening:
└─ Review completed tasks (all LEDs off = all done!)
```

## 🔮 Future Enhancements

### Planned Features:

- 🔊 **Buzzer Alarm System** (Next Priority!)
  - Add a buzzer for audio alerts
  - Use it as a **year-round alarm** without manual setup
  - Set events in calendar = automatic alarms for entire year!
  - **Extra snooze button** to turn off buzzer alarm
  - Different beep patterns for each task type
  - Perfect for waking up or important deadlines

- 📱 **Add Events from Anywhere**
  - Since it syncs with Google Calendar, you can add/edit events from:
    - Your phone 📱
    - Laptop 💻
    - Any device with internet 🌐
  - Changes reflect automatically on ESP32!

- 🚀 **True Portability**
  - ESP32 is already portable!
  - Just need USB-C power bank
  - Carry it anywhere - dorm, library, coffee shop
  - As long as there's WiFi, it works!

- 🎨 **RGB LEDs**
  - Color-coded priority levels
  - Breathing effects for urgent tasks
  - Customizable colors per event

- 🔧 **Permanent Build**
  - Switch from breadboard to **soldered PCB**
  - More reliable connections
  - Compact and professional look
  - Add custom enclosure/case

- 🔋 **Battery Operation**
  - Add power bank or battery pack
  - Sleep mode for power saving
  - Solar charging option

- 📊 **Analytics Dashboard**
  - Task completion statistics
  - Time management insights
  - Weekly/monthly reports

## 🐛 Troubleshooting Guide

### LED Issues

| Problem | Possible Causes | Solution |
|---------|----------------|----------|
| LED not turning ON | • Event keyword not matching<br>• Event not in 'reminder' calendar<br>• WiFi disconnected | • Check exact keyword spelling<br>• Verify calendar name<br>• Check Serial Monitor for WiFi status |
| LED stays ON after event ends | • Event still active in calendar<br>• No end time set<br>• Update delay (10 sec) | • Wait 10 seconds for next check<br>• Verify event has end time<br>• Press button to turn off manually |
| Wrong LED turning ON | • Multiple keywords in title<br>• Pin configuration mismatch | • Use only one keyword per event<br>• Check pin numbers in code |

### Connection Issues

| Problem | Solution |
|---------|----------|
| "WiFi connected" but no data | • Check Google Script deployment<br>• Verify Script ID in code<br>• Test Script URL in browser |
| "HTTP Error" in Serial Monitor | • Script not set to "Anyone" access<br>• Wrong Script URL<br>• Internet connection issue |
| Can't upload code | • Close Serial Monitor<br>• Check correct COM port<br>• Hold BOOT button during upload |

### Google Script Issues

| Problem | Solution |
|---------|----------|
| Script not returning data | • Calendar name must be 'reminder'<br>• Redeploy as Web App<br>• Check calendar permissions |
| Events not detected | • Event must be happening NOW<br>• Check event start/end times<br>• Verify keyword in title |

## 📊 Technical Specifications

### Software
- **Platform**: Arduino IDE
- **Framework**: Arduino Core for ESP32
- **Language**: C++ (Arduino)
- **Communication**: HTTPS (TLS/SSL)
- **API**: Google Apps Script Web App

### Hardware
- **Microcontroller**: ESP32 (Xtensa dual-core 32-bit)
- **Clock Speed**: 240 MHz
- **WiFi**: 802.11 b/g/n
- **GPIO**: 4 LEDs + 4 Buttons
- **Power**: 5V USB (500mA typical)

### Performance
- **Calendar Check Interval**: 10 seconds
- **Button Response Time**: <50ms
- **Auto Shutoff Delay**: 2 seconds after button press
- **WiFi Reconnect**: Automatic
- **Memory Usage**: ~15% RAM, ~78% Flash

## 📸 Project Gallery

<!-- Add your photos here -->
![Complete Device Setup](images/device-photo.jpg)
*The complete reminder system on my study desk*

![Circuit Breadboard View](images/circuit.jpg)
*ESP32 with 4 LEDs and buttons on breadboard*

![LEDs in Action](images/working.jpg)
*Multiple LEDs indicating active tasks*

![Close-up Components](images/components.jpg)
*ESP32 board and connections detail*

## 🎓 My Learning Journey

### What I Learned Building This:

**Technical Skills:**
- **ESP32 WiFi Management** - Connecting to networks and maintaining stable connections
- **HTTPS Communication** - Secure requests to Google Apps Script
- **Google Apps Script** - Building web APIs for calendar integration
- **State Machine Design** - Managing LED states (none → due → done)
- **Hardware Interfacing** - GPIO control, button debouncing, LED management
- **Real-time Sync** - Keeping ESP32 synchronized with cloud calendar

**Hardware Experience:**
- Circuit design on breadboard
- Working with resistors and understanding current limiting
- Button interfacing with internal pullups
- Proper LED connections and brightness control

**Problem Solving:**
- Debugging WiFi connection issues
- Handling calendar API responses
- Managing multiple task states simultaneously
- Optimizing update intervals for responsiveness

### Practical Life Skills:

- **Time Management** - Physical reminders work better than phone notifications!
- **Task Prioritization** - Visual cues help focus on current tasks
- **Reduced Phone Dependency** - No need to constantly check phone for reminders
- **Improved Productivity** - Can't ignore a glowing LED on your desk!
- **Building Useful Tools** - Creating solutions for real problems

### Project Management:

- **Rapid Prototyping** - Built entire system in 1 day with available components
- **Iterative Improvement** - Starting with breadboard, planning PCB version
- **Future Planning** - Identifying improvements (buzzer, bigger breadboard, soldering)

---

## 💡 Recommendations for Your Build

### Hardware Improvements I'm Planning:

1. **Resistor Selection**
   - ⚠️ My 300Ω resistors make LEDs **too bright** for desk use
   - ✅ **Use 350Ω resistors** for comfortable brightness
   - Test different values if you want dimmer/brighter LEDs

2. **Breadboard Size**
   - I used a small breadboard (works but messy)
   - **Get a larger breadboard** from the start
   - Saves time, looks cleaner, easier to debug
   - Worth the extra $2-3!

3. **Buzzer Addition**
   - Planning to add buzzer for audio alerts
   - **Game changer:** Set calendar events = automatic alarm for entire year!
   - No more manual alarm setting every night
   - Add extra button just for snooze/turning off buzzer

4. **Permanent Build (Future)**
   - Currently on breadboard for easy modifications
   - Planning to **switch to soldering on PCB**
   - More reliable, no loose connections
   - Professional look with custom case

### If You're Building This:

**Start Simple:**
- Use breadboard first (like I did)
- Test everything before soldering
- Small breadboard is fine to start

**Upgrade Path:**
1. Build on breadboard → Test everything
2. Add buzzer when ready → Year-round alarm system!
3. Get larger breadboard → Cleaner build
4. Final version → Solder on PCB for permanent use

**Budget Approach:**
- Start with what you have (I built in 1 day!)
- Improve iteratively as you use it
- Each upgrade teaches something new

## 📁 Repository Structure

```
esp32-calendar-led/
├── rem.ino              # Main ESP32 Arduino code
├── script.js            # Google Apps Script
├── README.md            # This file
├── .gitignore          # Git ignore rules
└── images/             # Device photos
    ├── device-photo.jpg
    ├── circuit.jpg
    └── working.jpg
```

## 🤝 Contributing

Found a bug? Have an idea? Contributions welcome!

### Ways to Contribute:
- 🐛 Report bugs via Issues
- 💡 Suggest features
- 🔧 Submit pull requests
- 📖 Improve documentation
- ⭐ Star the repository!

### Development Setup:
```bash
git clone https://github.com/Saugatojha/esp32-calendar-led.git
cd esp32-calendar-led
# Make changes, test, and submit PR
```

## 📜 License

MIT License - Free to use, modify, and distribute!

See [LICENSE](LICENSE) file for details.

## 🙏 Acknowledgments

- **Original Concept**: Andreas Spiess & Daniel Willi (ESP8266 version)
- **Adaptation**: Enhanced for ESP32 with auto-shutoff feature
- **Tools**: Arduino IDE, Google Apps Script, ESP32 Arduino Core
- **Inspiration**: The need for better student time management

## 📞 Contact & Support

**Saugato Jha**
- GitHub: [@Saugatojha](https://github.com/Saugatojha)
- Project: [esp32-calendar-led](https://github.com/Saugatojha/esp32-calendar-led)

### Get Help:
- 📝 Open an [Issue](https://github.com/Saugatojha/esp32-calendar-led/issues)
- 💬 Start a [Discussion](https://github.com/Saugatojha/esp32-calendar-led/discussions)
- ⭐ Star if this helped you!

---

<div align="center">

### ⭐ If this project helped you, give it a star! ⭐

**Built with ❤️ by a student, for students**

*Making productivity physical, one LED at a time* 💡

</div>
