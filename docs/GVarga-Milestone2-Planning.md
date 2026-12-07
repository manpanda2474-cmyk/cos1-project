> Use this worksheet to plan the next phase of your project **before you begin coding**
> Be clear, specific, and intentional—this will guide your development this week.

---
## 📌 Project Overview

**Project Name:**
→   TUI Typing
  
**What does your program currently do? (1–3 sentences)**   
→ My program currently displays state onto the screen, has simple testing tools for typing tests, and has a functioning input system.

---
## 🔍 Current Progress Check  
  
**What is working right now?**   
→   render server, input buffer, frame time limiter, main loop
  
**What is NOT working or incomplete?**   
→   typing tests are incomplete, nothing is nonfunctional
  
**What feels confusing or messy in your code?**   
→ there's some pain points with how tests are managed at the moment, and I want to refactor them.

---
## 🚀 Feature Planning  
  
List the features you plan to add or improve this week.  
  
### Feature 1  
**Name:**   
→   Timed Typing Tests
  
**What does this feature do?**   
→   This should be a simple timed typing test where the user just types words on the screen for x amount of seconds.
  
**Why is this feature important?**   
→   It's the most popular way to test typing! My program would be sorely incomplete without this feature.
  
---
### Feature 2  
**Name:**   
→   Test Generation
  
**What does this feature do?**   
→   Generates the words to be tested.
  
**Why is this feature important?**   
→   It's what drives the typing tests. You need words to type for a test about typing, after all.
  
---
  
### Feature 3 (optional)  
**Name:**   
→   Results screen
  
**What does this feature do?**   
→   This shows your results after the test is over. This would be WPM, accuracy, etc.
  
**Why is this feature important?**   
→   It shows the user how they did on their test. The point of taking the test is to be shown how you did.
  
---
## 🧩 System Design Updates  
  
**Will you need to create any new classes? If so, which ones?**   
→   I plan on using a TestRunner abstract base class and then making a TimedTestRunner so that I can easily add other types as time goes on.
  
**Will you modify any existing classes? How?**   
→   The render server will likely be modified to add an end screen, and to be able to interact with my new testing structures.
  
**What data structures will you use (vectors, 2D vectors, etc.)?**   
→   Most of my work from here on out will be adding to existing vectors and creating/managing std::chrono::time_point types. Most of the complexity here is logical.
  
---
## 🔄 Program Flow  
  
**Describe how a user interacts with your program:**  
  
1. Program starts →   User is shown an initial timed test for 30 seconds.
2. User chooses →   User types to start the test
3. Program responds →   Test begins, user finishes the test
4. Loop/next step →   User can create a new test by pressing Tab, process repeats.
  
---
## 🎯 Usability Improvements  
  
How will you make your program easier to use this week?  
  
- Clearer prompts:   
→   I will add a piece of text telling users how to start/restart tests
  
- Better error handling:   
→   I will have to make sure I don't have any pointer problems, as I am working with null pointers and creating/destroying heap objects. My input is already sandboxed and standardized. I have the liberty of working with individual characters!
  
- Improved menu/navigation:   
→   Better labelling. I don't have a "menu" yet, but plan to make one soon.
  
---
## ⚠️ Potential Challenges  
  
**What do you think will be the hardest part this week?**   
→   Probably the end screen and wrangling the render server. I'm not sure how I'll do that yet.
  
**What is your plan if you get stuck?**   
→   I will likely ask for help, either from instructors if available or AI.
  
---
  
## 📈 Level Up Goal  
  
**What skill are you focusing on improving this week?**   
→   I want to be super sure I'm managing my heap objects properly, and properly guarding against use-after-free and dereferencing nullptrs.
  
**What will you do to improve it?**   
(e.g., tutorial, practice, debugging, office hours)   
→   I will check all pointer dereferences and make sure they are wrapped in nullptr checks or logical boundaries that prevent that from happening.
  
---
## 🗓️ Task Breakdown (GitHub Issues Planning)  
  
List the tasks you plan to create as GitHub Issues:  
  
- [ ]   Typing Test Runner (base class)
- [ ]   Timed Typing Test
- [ ]   End Screen
- [ ]   
  
---
  
## 🔥 Final Check  
  
Before you start coding, ask yourself:  
  
- [x] Do I know what I’m building this week?   
- [x] Do I know where to start?   
- [x] Did I break my work into small tasks?   
  
If yes → start coding 🚀   
If no → refine your plan first   
  
---
## 😈 Final Thought  
  
> Plan it now… or debug it later.