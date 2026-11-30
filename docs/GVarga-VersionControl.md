# Instructions

Update this document where indicated [look for the brackets!]. Replace text inside the brackets with your own information. For example: Course Name should be the name of this course, and not the generic words "Course Name".

<br>

## [ COS119-L: Project and Portfolio 1]

- **[ Gavin Varga ]**
- **[ 11/30 ]**

This paper addresses some of the topic matter covered in research and activity this week. Be sure to include reference links below to the research and information you used to complete this assignment.

## Topic: Terminal

Professional developers use Terminal daily. It's essential to understand some fundamental commands to use the application.

Update the information below to demonstrate your knowledge on this topic.

**1. Using Terminal, there are essential commands to know.**

List the correct Terminal commands to do the actions listed below. Replace **CMD** with the correct command sequence. You can keep or enhance the brief description.

**The last bullet provides an example**.

- cls : Clear the Screen
- pwd: Print the "Working Directory"
- dir : List files and folders
- dir /A: List files and folders, including invisible files
- dir /N (?): List all files and folders, in human readable form
- cd: Change directory
- cd C:/ (cd /) : Change directory, go to root directory
- cd %USERPROFILE% : Change directory and go to user home directory
- cd .. : Change directory, go up one folder level
- cd ../.. : Change directory, go up two folder levels
- cd %USERPROFILE%/Desktop : Change directory to my desktop!

**2. Using Terminal...**

**Folder Drop:** Try typing "cd" followed by a space, and then drag a folder into terminal and press return. Test this out and describe your results below.

[ Dragging the folder into the terminal pasted the directory, allowing me to easily navigate to it. ]

## Topic: Version Control & Git

Version control, also known as revision control, records changes to a file or set of files over time so that you can recall specific versions later. In this class, we are learning Git. Update the information below where indicated.

**1. There are three types of version control.**

[ Name & describe the three types of version control here.]

**2. Using Terminal, there are also essential Git commands to know.**

List the correct Git commands to do the actions listed below in Terminal. Replace CMD with the correct command and keep or enhance the brief description.

- [ git clone {url} ]: Clone a repository
- [ git config --global user.name {input} ]: Set-up a global user name
- [ git config --global user.email {input} ]: Set-up a global email address (to match my GitHub account email)
- [ git status ]: Shows the current state of your directory and staging area
- [ git add . ]: Add modified files to the next commit
- [ git commit -m "{message}" ]: Make a commit with a new message
- [ git log ]: Show my commit history
- [ git help ]: Show Git's help screen

**3. Connecting to GitHub using Terminal.**
HTTPS is the the correct way to connect to GitHub in this course. Describe how you connect to GitHub from Terminal using this protocol. What steps do you take?

[ You don't need to "connect" with github to clone a public repository, but to clone a private one you either need to have a valid ssh/gpg key set up or use the github cli and "gh auth". ]

**4. Using .gitignore and Why it's Important**  
Most repositories contain a .gitignore file.

- What is the purpose of this file?
  <br>
  [.gitignore is a list of files to not track in the versioning scheme. This makes it easier to navigate your project in git without worrying about accidentally uploading important files (such as .env).]

- What is the "**.DS_Store**" file and why would you want to ignore it?
  <br>
  [I believe it is something about your Mac setup, but I'm not sure past that. It's not something I would want on my repo, because it's not code and it's not necessary to compile or run (usually).]

- What other file or folder would you want to add to a .gitignore file and why?
  <br>
  [.env holds private credentials usually. This would be bad to go up on a repo!]

<br>

# Reference Links

Replace the example references below with your own links and recommended resources. It is acceptable to provide multiple links for a single topic and to use material provided to you in this class. You are encouraged to link to your own independent research as well.

[ I knew all of these things already, but most of my learning historically has been through the git help manuals, various stackoverflow answers, and websites like GeeksForGeeks and W3Schools. ]

**Terminal Commands**  
[Site Address](https://www.someaddress.com/full/url/)

**Three Types of Version Control**  
[Site Address](https://www.someaddress.com/full/url/)

**Git Commands**  
[Site Address](https://www.someaddress.com/full/url/)

**Connecting to GitHub using Terminal**  
[Site Address](https://www.someaddress.com/full/url/)

**Using .gitignore and Why it's Important**  
[Site Address](https://www.someaddress.com/full/url/)
