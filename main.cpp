#include <iostream>
#include <sqlite3.h>
#include <string.h>
#include <string>
#include <sstream>
using namespace std;

int print_rows(void *unused, int count, char **data, char **columns) { //Prints rows
  for (int i = 0; i < count; ++i) {
    printf("%s ", data[i]);
  }
  printf("\n");
  return 0;
}

int print_columns(void *unused, int count, char **data, char **columns) { //Prints columns
    printf("%s ", data[1]);
    return 0;
}

int check_username(void *data, int argc, char **argv, char **columns) {
    if (argc > 0 && argv[0] != nullptr) {
      int count = atoi(argv[0]);  // Convert the result to integer
      if (count > 0) {
	return 1;
      } 
      else {
        return 0;
      }
    }
    return 0;
}
int get_last_id(void *data, int argc, char **argv, char **columns) {
    if (argc > 0 && argv[0] != nullptr) {
        int *last_id = (int*) data;
        *last_id = atoi(argv[0]);  // Convert the result to integer
    }
    return 0;
}

string generate_username(const string& name) {
    string username;
    for (char c : name) {
        if (!isspace(c)) {  // Remove spaces
            username += tolower(c);  // Convert to lowercase
        }
    }
    return username;
}
int main(int argc, char* argv[]) {
  sqlite3* db;
  sqlite3_stmt* stmt;
  const char* tail;
  int result;

  //Opening the database
  result = sqlite3_open(argv[1], &db);
  if(result) {
    printf("Can't open database: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 0;
  }

  else {
    printf("Opened database successfully\n");
  }


  //Prepare SQL statement
  string sql = "SELECT id, title, dept, num FROM Course WHERE id = ?;";
  
  result = sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, &tail);
  if(result != SQLITE_OK) {
    printf("Failed to prepare statement: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 0;
  }

  //Students Register for Classes (SQL INSERT)
  //New vs Returning user
  //Students should see a list of courses
  //Show courses the current student has signed up for

  //Professors need a list of courses they're teaching
  //List of all students enrolled in a course

  //Registrar create classes
  //Change course title and enrollment cap
  //Change name of students and professors
  //Student transcripts

  while(1) {
    /*printf("Login (Student, Professor, Registrar, or Quit): ");
    string login;
    cin >> login;

    if(login == "Quit" or login == "quit") {
      break;
    }

    else if(login == "Student" or login == "student") {
      bool login_check = false;
      while(login_check == false) {
        printf("Are you a returning or new student (enter returning, new, or exit): ");
        string response;
        cin>>response;
        cout<<endl;

        if(response == "new") {
          int last_id = 0;
          string query = "SELECT MAX(id) FROM Students;";
          int result = sqlite3_exec(db, query.c_str(), get_last_id, &last_id, NULL);
	  int new_id = last_id + 1;

	  string name;
	  cout<<"Enter student's name: ";
	  cin>>name;
	  string username = generate_username(name);

	  cout<<"Attempting to Insert"<<endl;
	  query = "INSERT INTO Student (id, name, username) VALUES (" + to_string(new_id) + ", '" + name + "', '" + username + "');";
	  result = sqlite3_exec(db, query.c_str(), nullptr, nullptr, nullptr);
	  if(result == SQLITE_OK) {
	    cout<<"Account Made, username is"<<username<<endl;
	  }
	  else { 
	   cout<<"Error: Account Creation Failed"<<result<<"and"<<SQLITE_OK<<endl; 
	  cout<<new_id<<name<<username<<endl;
	  }
	}
        
	else if(response == "returning") {
          printf("Enter your username: ");
	  string username;
	  cin>>username;
	  cout<<endl;
	  string query = "SELECT COUNT(*) FROM Student WHERE username = '" + username + "';";
	  const char* user = query.c_str();
	
	  if(sqlite3_exec(db, user, check_username, NULL, NULL) > 0) {
	    printf("Login Success\n");
	    login_check = true;
	  }
	  else {
	    printf("Login Failed\n");
	    login_check = false;
	  }
        }
	else if(response == "exit") {
	  break;
	}
      }
    }
    //else if(login == "Professor" or login == "professor") {}
    //else if(login == "Registrar" or login == "registrar") {}
*/
    /*Printing the entire table of Columns and Rows*/
    //printf("Enter Course, Section, Prof, Student, Takes, Available, Department, Professor, Quit: ");
    /*cout<<"These are your following options"<<endl;
    cout<<"--------------------------------------"<<endl;
    cout<<"Available shows all available courses this Fall"<<endl;
    cout<<"Department lets you search all courses this Fall under a department of your choosing"<<endl;
    cout<<"Professor lets you search what classes a specific professor is teaching this Fall"<<endl;
    cout<<"Add lets you add courses to the database"<<endl;
    cout<<"All lets you see all courses in the database"<<endl;
    cout<<"Quit lets your exit the program"<<endl;
    cout<<"Edit lets you made edits to Course title, Student name, Professor name, or Section capacity"<<endl;
    cout<<"Times lets you see what courses meet during given range of time"<<endl;
    **TO DO**
    cout<<"Register lets a student register for a class"<<endl;
    cout<<"Schedule lets a student view their schedule"<<endl;
    cout<<"Enrolled lists all students enrolled in a course"<<endl;
    cout<<"Full lists all classes that aren't full (0)
    cout<<"--------------------------------------"<<endl;
*/
    printf("Pick an Option -> Available, Department, Professor, Add, All, Edit, Times, Register, Schedule, Enrolled, Full, Quit: ");
    string get_table;
    cin>> get_table;

    //Print available courses based on fall
    if(get_table == "Available") {
      //This prints Table Rows/Information ****
      cout<<"All courses falling under the Fall semester."<<endl;
      string query = "Select Course.title, Course.num FROM Section JOIN Course ON Section.course_id = Course.id WHERE Section.semester = 'Fall';";
      //select Course.title, Course.id FROM Section JOIN Course ON Section.course_id = Course.id;
      const char* chosen_table = query.c_str();
      result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
      printf("\n");
    }

    //Print available courses based on dept 
    else if(get_table == "Department") {
      printf("List of Departments\n");
      string query = "Select DISTINCT Course.dept FROM Course;";
      const char* chosen_table = query.c_str();
      result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
      printf("\n");

      printf("What department are you looking for?: ");
      cin>>get_table;
      cout<<"All courses falling under " + get_table + " department being offered in the Fall."<<endl;
      query = "Select Course.title, Course.num, Course.dept FROM Section JOIN Course ON Section.course_id = Course.id WHERE Course.dept = '" + get_table + 
	"' AND Section.semester = 'Fall';";
      chosen_table = query.c_str();
      result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
      printf("\n");
    } 

    //Prints Courses a specific professor is teaching
    else if(get_table == "Professor") {
      printf("This is a list of Professors\n");
      string query = "Select Prof.name FROM Prof;";
      const char* chosen_table = query.c_str();
      result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
      printf("\n");

      printf("Enter the name of a Professor to see what they teach: ");
      cin.ignore();
      string full_name;
      getline(cin, full_name);
      cout<<endl;
      cout<<"All courses falling under " + full_name + " being offered in the Fall."<<endl;
      query = "Select Course.title, Course.num FROM Section JOIN Course ON Section.course_id = Course.id JOIN Prof ON Section.prof_id = Prof.id WHERE Section.semester = 'Fall' AND Prof.name = '" + full_name + "';";
      //cout<<query<<endl;
      chosen_table = query.c_str();
      result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
      printf("\n");
    }

    //Adding a Course into the .db **NOTE** DOESNT UPDATE SECTION SO THESE DONT HAVE A CRN, SEMESTER, YEAR, PROFESSOR, OR STUDENT ID ASSIGNED
    else if(get_table == "Add") {
   // INSERT INTO Course (title, dept, num) VALUES ('History of America I', 'HIST', '100');
      cin.ignore();
      printf("You are adding a course to the database.\n");
      printf("Enter Course Name: ");
      string name;
      getline(cin, name);
      cout<<endl;

      printf("Enter Course Department: ");
      string dept;
      cin>>dept;
      cout<<endl;

      printf("Enter Course Number: ");
      string num;
      cin >> num;
      cout<<endl;

      cout<<"Creating Course "<<name<<" "<<dept<<" "<<num<<endl;
      string query = "INSERT INTO Course (title, dept, num) VALUES ('" + name + "', '" + dept + "', '" + num + "');";
      const char* chosen_table = query.c_str();
      result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
      printf("\n");
    }

    else if(get_table == "All") { //Add specific listings for student, prof, course
     printf("Printing ALL Course title, dept, and num\n");
     string query = "select title, dept, num from Course;";
     const char* chosen_table = query.c_str();
     result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
     printf("\n");

    }

    else if(get_table == "Edit") {
      printf("What would you like to edit: Course, Student, Professor, Capacity?: ");
      cin.ignore();
      string option;
      cin >> option;

      if(option == "Course") {
        printf("This is a list of Courses\n");
        string query = "Select Course.id, Course.title FROM Course;";
        const char* chosen_table = query.c_str();
        result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
        printf("\n");

	printf("Enter the ID of the Course title you wish to change: ");
	string id;
	cin>>id;
	cout<<endl;
	
	printf("Enter the new name for the course: ");
	string name;
	cin.ignore();
	getline(cin, name);
	cout<<endl;

	//update dept and num
	query = "UPDATE " + option + " SET title = '" + name + "' WHERE id = " + id + ";";
	chosen_table = query.c_str();
	result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
	printf("\n");

      }
      else if(option == "Student") {
        printf("This is a list of Students\n");
        string query = "Select Student.id, Student.name FROM Student;";
        const char* chosen_table = query.c_str();
        result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
        printf("\n");

	printf("Enter the ID of the Student name you wish to change: ");
        string id;
        cin>>id;
        cout<<endl;

	printf("Enter the new name for the Student: ");
        string name;
        cin.ignore();
        getline(cin, name);
        cout<<endl;

        query = "UPDATE " + option + " SET name = '" + name + "' WHERE id = " + id + ";";
        chosen_table = query.c_str();
        result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
        printf("\n");

      }
      else if(option == "Professor") {
        printf("This is a list of Professors\n");
        string query = "Select Prof.id, Prof.name FROM Prof;";
        const char* chosen_table = query.c_str();
        result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
        printf("\n");

	printf("Enter the ID of the Professor name you wish to change: ");
        string id;
        cin>>id;
        cout<<endl;

	printf("Enter the new name for the Professor: ");
        string name;
        cin.ignore();
        getline(cin, name);
        cout<<endl;

        query = "UPDATE Prof SET name = '" + name + "' WHERE id = " + id + ";";
        chosen_table = query.c_str();
        result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
        printf("\n");


      }
      else if(option == "Capacity") {
        printf("This is a list of Course Names and Course Number followed by the Section CRN and Section Capacity\n");
        
	string query = "Select Course.title, Course.num, Section.crn, Section.capacity FROM Section JOIN Course ON Section.course_id = Course.id;";
        const char* chosen_table = query.c_str();
        result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
        printf("\n");

	printf("Enter the crn of the Section Capacity you wish to change: ");
        string id;
        cin>>id;
        cout<<endl;

        printf("Enter the new Capacity for the Section: ");
        string cap;
        cin.ignore();
        getline(cin, cap);
        cout<<endl;

        query = "UPDATE Section SET capacity = '" + cap + "' WHERE crn = " + id + ";";
	chosen_table = query.c_str();
        result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
        printf("\n");

      }
      
      else
	cout<<"Invalid Option\n";
    }

    else if(get_table == "Times") {
      cout<<"Would you like to see Courses on MWF or TTH?: "<<endl;
      string days;
      cin >> days;
      cout<<endl;

      cout<<"What's the min period you would like to see?"<<endl;
      string min_period;
      cin>>min_period;

      cout<<"What's the max period you would like to see?"<<endl;
      string max_period;
      cin>>max_period;

      string query = "Select Course.title, Course.num, Section.mtgdays, Section.mtgperiod FROM Section JOIN Course ON Section.course_id = Course.id WHERE Section.semester = 'Fall' AND Section.mtgdays = '" 
	+ days + "' AND Section.mtgperiod BETWEEN '" + min_period + "' AND '" + max_period + "';";
      //cout<<query<<endl;
      //select Course.title, Course.id FROM Section JOIN Course ON Section.course_id = Course.id;
      const char* chosen_table = query.c_str();
      result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
      printf("\n");
    }

    else if(get_table == "Register") {
      printf("List of Students and their IDs\n");
      string query = "Select Student.id, Student.name FROM Student;";
      const char* chosen_table = query.c_str();
      result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
      printf("\n");

      printf("Enter your ID: ");
      string id;
      cin >> id;
      cout<<endl;

      printf("List of Course Sections and their CRNS\n");
      query = "Select Course.title, Course.num, Section.crn FROM Course JOIN Section ON Course.id = Section.course_id;";
      chosen_table = query.c_str();
      result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
      printf("\n");

      printf("Enter the CRN of the Course you want to take: ");
      string crn;
      cin >> crn;
      cout<<endl;

      query = "INSERT INTO Takes (student_id, crn) VALUES ('" + id + "', '"
	+ crn + "');";
      //cout<<query<<endl;
      chosen_table = query.c_str();
      result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
      printf("\n");


    }
    
    else if(get_table == "Schedule") {
      printf("List of Students and their IDs\n");
      string query = "Select Student.id, Student.name FROM Student;";
      const char* chosen_table = query.c_str();
      result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
      printf("\n");

      printf("Enter your id: ");
      string id;
      cin>>id;
      cout<<endl;

      printf("These are the Classes you are Registered for\n");
      query = "Select DISTINCT Course.title, Course.num FROM Course JOIN Section ON Course.id = Section.course_id JOIN Takes ON Section.crn = Takes.crn WHERE Takes.student_id = '" + id + "';";
      //cout<<query<<endl;
      chosen_table = query.c_str();
      result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
      printf("\n");

    
    }
    else if(get_table == "Enrolled") {
      printf("List of Professors and their IDs\n");
      string query = "Select Prof.id, Prof.name FROM Prof;";
      const char* chosen_table = query.c_str();
      result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
      printf("\n");

      printf("Enter your id: ");
      string id;
      cin>>id;
      cout<<endl;

      cout<<"These are the Classes you are Teaching\n";
      //cout<<query<<endl;
      query = "SELECT Course.title, Course.num FROM Course JOIN Section ON Course.id = Section.course_id JOIN Prof ON Section.prof_id = Prof.id WHERE Prof.id = '" + id + "';";
      chosen_table = query.c_str();
      result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
      printf("\n");

      cout<<"Enter a Class num to see Enrollment Listing: ";
      string num;
      cin >> num;
      cout << endl;

      query = "SELECT Student.name FROM Course JOIN Section ON Course.id = Section.course_id JOIN Takes ON Section.crn = Takes.crn JOIN Student ON Takes.student_id = Student.id WHERE Course.num = '" + num + "';";
      //cout<<query<<endl;
      chosen_table = query.c_str();
      result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
      printf("\n");
    }
   
    else if(get_table == "Full") {
      printf("These Classes still have x amount of capacity left\n");
      string query = "Select Course.title, Section.capacity FROM Course JOIN Section ON Course.id = Section.course_id WHERE Section.capacity > 0;";
      //cout<<query<<endl;
      const char* chosen_table = query.c_str();
      result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
      printf("\n");

    } 
    else if(get_table == "Quit")
      break;
    
    else
      cout<<"Invalid Input\n";

    /*    //This prints Table Columns/Titles ******
    string query = "pragma table_info(" + get_table + ");";
    const char* chosen_table = query.c_str();
    result = sqlite3_exec(db, chosen_table, print_columns, NULL, NULL);
    printf("\n");

    //This prints Table Rows/Information ****
    query = "select * from " + get_table + ";";
    chosen_table = query.c_str();
    result = sqlite3_exec(db, chosen_table, print_rows, NULL, NULL);
    printf("\n");
  }

    string input;
    cout<<"Enter Valid ID: ";
    cin >>input;
    sqlite3_bind_text(stmt, 1, input.c_str(), -1, SQLITE_STATIC);

    while((result = sqlite3_step(stmt)) == SQLITE_ROW) {
      int numColumns = sqlite3_column_count(stmt);
      for (int i=0; i<numColumns; i++) {
        cout<< sqlite3_column_name(stmt, i) << ": "<<(char*)sqlite3_column_text(stmt, i)<<endl;
      }
    }*/
  } 
  cout<<"Closing Data Base"<<endl;
  sqlite3_close(db);
  return 0;
}

  //return 0;
//}
