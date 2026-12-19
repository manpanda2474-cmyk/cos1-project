# 🚀 Welcome to Project & Portfolio!

# Project & Portfolio 1

### Student First & Last Name

Hello my name is Gavin. I am a student from VA. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

<br>

## 📢 &nbsp; Weekly Stand Up

Each week I will summarize my milestone activity and progress by writing a stand-up. A stand-up is meant to be a succinct update on how things are going. Use these prompts as a guide on what to write about:

⚙️ Overview - What I worked on this past week
<br>
🌵 Challenges - What problems did I have & how I'm addressing them
<br>
🏆 Accomplishments - What is something I "leveled up" on this week
<br>
🔮 Next Steps - What I plan to prioritize and do next

<br>

### Week 1

Overview: I was out of the house for most of the week, so I didn't get as much done as I might've wanted to. I refactored my rendering server to comfortably build out my outputs, and submit them to cout simultaneously. I also fixed up some smaller details around current architecture.

Challenges: Turns out that writing to the TUI in coherent ways on a frame system is quite difficult. I found it quite hard to maintain state and wrap my head around how everything should be piped together.

Accomplishments: I got it working! That's kind of the biggest thing. I am now able to display the test, display the words typed by the user, and even got some extra sauce on there.

Next Steps: Next up is working on the test generation and management systems. The render server I made should be able to be easily hooked up into anything else I make, so it shouldn't be too hard to be comfortable testing those new systems.

### Week 2

Overview - Over the past week I worked on a pop-up menu system, showing people inputs and giving them control over what kind of test they're doing and the goal of the test. I also added theme support, too. This came with a good amount of refactoring and moving things around, but I have the ground work to add almost anything over week 3 & 4.

Challenges - My biggest problem was with making sure my pop-up could affect and modify the state across the entire program. I didn't want to have a messy network of recursive inclusions, so I opted to have a central & global struct that maintains shared state. This doesn't include any other files, so it can be seen & modified from anywhere. I have to be careful about how it's consumed & used, though.

Accomplishments - I got the project roughly where I want it in terms of structure. I'm quite happy with it, and don't expect any other major problems that need restructuring or rewriting.

Next Steps - Next week, I'd like to focus on adding more settings and comfort features. I'd like to add sounds, some for-fun mode modifiers, and a live WPM counter during the test. I'd also like to improve the search on my menu.

### Week 3

Overview:
I worked mostly on some cleanup and refactoring. I changed how the render server calculates line breaks and other rendering, allowing a zen mode to be done. Zen is essentially just a free typing session. go wild!

Improvements:
- zen mode
- render server is now more robust
- live wpm tracker + mode/goal text

Challenges:
My code previously used the test word set as the basis for all calculations made by the render server. This gave some challenge as a zen mode explicitly has no test word set, because you're supposed to type what you want at your own pace. I could theoretically hack this together by setting the test word set to the typed words as the user typed, but I thought it would be easier to just refactor the render server to use whatever was larger.

Next Steps:
I want to refactor some of the popup stuff to simplify menu creation, likely using reusable functions and whatnot. I also want to add support for symbols, and then work on getting the test generator to support some extra shenanigans. I also should replace the word set, which I'll likely just use monkeytype's word list since it's public. I should also add options for different test sets, since it shouldn't be tooooooo hard.

### Week 4

Overview
This past week has been rather busy for me, as it's the holidays. I did sit down and spend a good amount of time doing some bug hunting, however. Most of this week was just for bugs, but I made some QoL changes too.

Project Wrap-Up
As said before most of my time was spent on bugs. My application is feature complete outside of stretch goals, and I'm happy with the progress I've made. In the past week, I made spaces count as characters for the WPM calculations, and expanded the set of accepted characters to include numbers and symbols. I did the last part as a setup for more complex modes, but those would've taken a lot of refactoring to get done before the end of the month.

Challenges
Bug hunting is really frustrating when you don't really know quite what you're looking for. I know that there are bugs in my program, but where? What causes them? Long story short, I read through my entire project a handful of times, scrutinizing every line and variable to make sure the logic was correct. 

Biggest Takeaway
I learned quite a bit about some new C++ features throughout this project, and learned a lot about Windows APIs and the console. I think the biggest thing is the Windows API, since that is the gateway to essentially all input systems. I think the framework I created here is a good foundation for any projects I'd like to do in the future, even graphical applications.

Future Development
The biggest thing would be retooling how tests are generated. I think currently it's too static and doesn't have room for variable behavior. I'd like to see availability to create custom tests, or easy availability to create things like a Quotes mode which uses a passage of text as the test.
