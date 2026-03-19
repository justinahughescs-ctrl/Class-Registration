Justin Hughes
Lab 4

Progress Report
------------------
11/11/2024
- Set up a .db file w/ rows and columns
- Outline of main file w/ #include statements

11/12/2024
- Functions to print rows/columns
- Take in user input
- Print column names and row values
- Close connection to db
- Added prepare and bind statements -> need implementation

11/13/2024
- Fixed my prepare statement not being setup to print birthdate
- Fixed bind statement and added for loop to print contents given user input for ID
- Might switch to python? Haven't decided fully

11/29/2024
- Researched on sqlite3 in python
- Researched primary key set ups

11/30/2024
- Completed class .db table
- Added primary keys

12/1/2024
- Tried putting up a log in system to uniquely assign Student, Teacher, Registrar so they wouldn't see each other's stuff 
- Got Printing all Courses done

12/2/2024
- Cleaned up Code
- Messed around with login system more

12/3/2024
- Commented out login system (causing too many bugs)
- List all courses from a particular department that are in the Fall DONE
- List all courses taught by a professor in the Fall DONE
- Able to add courses to the db DONE
- Change course titles, capacities, student and professor names DONE
- Implemented at least one query involving JOIN DONE
- List all courses meeting during given range of times DONE
- Show student what course they're signed up for DONE
- Give professor a list of enrolled students in a specific course DONE
- Register student for a class in Fall DONE
- List all courses that aren't at 0 capacity DONE

To Do
------------------
Looks (Incomplete, you'll have to manually look at the table in sqlite3 to see
    some behind the seen stuff)
-For All : Add Student, Course, Prof
-For Edit : Add Capacity Course Name

What it Does
------------------
When you run the code you will be prompted with the following message:

Pick an Option -> Available, Department, Professor, Add, All, Edit, Times, Register, Schedule, Enrolled, Full, Quit:

Each Option Does the Following:

Available shows all available courses this Fall
Department lets you search all courses this Fall under a department of your choosing
Professor lets you search what classes a specific professor is teaching this Fall
Add lets you add courses to the database
All lets you see all courses in the database
Edit lets you made edits to Course title, Student name, Professor name, or Section capacity
Times lets you see what courses meet during given range of time
Register lets a student register for a class
Schedule lets a student view their schedule
Enrolled lists all students enrolled in a course
Full lists all classes that aren't full (0)
Quit lets your exit the program

Known Bugs
------------------
-I only stuck to the rubric so when adding a class you dont add like the dept, the mtg, semester, assigning a professor to it, etc.
so when creating new classes they won't show up
-Lots of security issues since I couldn't get my login thing to work properly, so for stuff involving registrar duties, ids can be seen by everyone
-When changing the name of the professor, the classes they teach disappear? (tried on running Professor again)
Compile / Run
------------------
compile main.cpp -lsqlite3

./a.out class.db

Test Case (Ran through each Option and showed the updated classes/names/schedule etc)
------------------
[jhughes@vonneumann proj4]$ ./a.out class.db
Opened database successfully
Pick an Option -> Available, Department, Professor, Add, All, Edit, Times, Register,                                                                                         Schedule, Enrolled, Full, Quit: Available
All courses falling under the Fall semester.
Data Structures 262
History of Andes 349

Pick an Option -> Available, Department, Professor, Add, All, Edit, Times, Register,                                                                                         Schedule, Enrolled, Full, Quit: Department
List of Departments
CS
HIST

What department are you looking for?: CS
All courses falling under CS department being offered in the Fall.
Data Structures 262 CS

Pick an Option -> Available, Department, Professor, Add, All, Edit, Times, Register,                                                                                         Schedule, Enrolled, Full, Quit: Professor
This is a list of Professors
Dr. Pika Chu
Justin Hughes
Dr. Chari Zard

Enter the name of a Professor to see what they teach: Dr. Pika Chu

All courses falling under Dr. Pika Chu being offered in the Fall.
History of Andes 349

Pick an Option -> Available, Department, Professor, Add, All, Edit, Times, Register,                                                                                         Schedule, Enrolled, Full, Quit: Add
You are adding a course to the database.
Enter Course Name: History of Pokemon II

Enter Course Department: POKE

Enter Course Number: 222

Creating Course History of Pokemon II POKE 222

Pick an Option -> Available, Department, Professor, Add, All, Edit, Times, Register,                                                                                         Schedule, Enrolled, Full, Quit: All
Printing ALL Course title, dept, and num
Data Structures CS 262
Operating Systems CS 442
History of Andes HIST 349
History of America I HIST 100
Test 2 Course Update HIST 101
History of China I HIST 232
History of Pokemon II POKE 222

Pick an Option -> Available, Department, Professor, Add, All, Edit, Times, Register,                                                                                         Schedule, Enrolled, Full, Quit: Edit
What would you like to edit: Course, Student, Professor, Capacity?: Course
This is a list of Courses
1 Data Structures
2 Operating Systems
3 History of Andes
4 History of America I
5 Test 2 Course Update
6 History of China I
7 History of Pokemon II

Enter the ID of the Course title you wish to change: 7

Enter the new name for the course: History of Digimon


Pick an Option -> Available, Department, Professor, Add, All, Edit, Times, Register,                                                                                         Schedule, Enrolled, Full, Quit: All
Printing ALL Course title, dept, and num
Data Structures CS 262
Operating Systems CS 442
History of Andes HIST 349
History of America I HIST 100
Test 2 Course Update HIST 101
History of China I HIST 232
History of Digimon POKE 222

Pick an Option -> Available, Department, Professor, Add, All, Edit, Times, Register,                                                                                         Schedule, Enrolled, Full, Quit: Times
Would you like to see Courses on MWF or TTH?:
MWF

What's the min period you would like to see?
1
What's the max period you would like to see?
7
Data Structures 262 MWF 3

Pick an Option -> Available, Department, Professor, Add, All, Edit, Times, Register,                                                                                         Schedule, Enrolled, Full, Quit: Times
Would you like to see Courses on MWF or TTH?:
MWF

What's the min period you would like to see?
5
What's the max period you would like to see?
6

Pick an Option -> Available, Department, Professor, Add, All, Edit, Times, Register,                                                                                         Schedule, Enrolled, Full, Quit: Register
List of Students and their IDs
1 Justin Hughes
2 Zach Morgan
3 Matthew Elias

Enter your ID: 1

List of Course Sections and their CRNS
Data Structures 262 1230
History of Andes 349 1231
Operating Systems 442 1232

Enter the CRN of the Course you want to take: 1232


Pick an Option -> Available, Department, Professor, Add, All, Edit, Times, Register, Schedule, Enrolled, Full, Quit: Schedule
List of Students and their IDs
1 Justin Hughes
2 Zach Morgan
3 Matthew Elias

Enter your id: 1

These are the Classes you are Registered for
Data Structures 262
History of Andes 349
Operating Systems 442

Pick an Option -> Available, Department, Professor, Add, All, Edit, Times, Register, Schedule, Enrolled, Full, Quit: Enrolled
List of Professors and their IDs
1 Dr. Pika Chu
2 Justin Hughes
3 Dr. Chari Zard

Enter your id: 3

These are the Classes you are Teaching
Data Structures 262

Enter a Class num to see Enrollment Listing: 262

Justin Hughes
Zach Morgan
Matthew Elias

Pick an Option -> Available, Department, Professor, Add, All, Edit, Times, Register, Schedule, Enrolled, Full, Quit: Full
These Classes still have x amount of capacity left
Data Structures 5
History of Andes 20
Operating Systems 20

Pick an Option -> Available, Department, Professor, Add, All, Edit, Times, Register, Schedule, Enrolled, Full, Quit: Quit
Closing Data Base

