My project was feature complete for an initial release. I initially wanted to try and do some "funbox" (goofy alternative) modes, but found that creating those would take severe reworking and rewriting. I added support for backgrounds on themes, and changed the word list. I also started accepting numbers and special characters, where previously the application only processed standard letters.

I did little refactoring, mostly going through the project and looking for bugs. This took quite a lot of time, but was worth it in the end I believe. The code base is quite nice to work in, and a lot of refactoring work has been done as I worked on the project in weeks 1 & 2. I caught some major bugs that would freeze the program, lock out tests, etc.
- Pressing space to start a test would lock out the test, never allowing it to start unless you backspaced and typed a real letter
- fixed some unsigned arithmetic issues, preventing over/under flows
- while the test is over, and we're displaying the end screen, input is polled for with a wait timer, allowing the program to sleep for longer
- fixed some issues with time display, making sure decimals/whole numbers are shown properly at the right times

The program now properly builds, containing all files needed to run. Otherwise, the changes to when the space key is allowed makes the test more consistent with how other typing tools do it. I also made sure that spaces are counted when calculating WPM, which made the WPM scores in my app deceptively low in comparison to other apps. It's ~17% of an increase.
