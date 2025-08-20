#include <iostream>
#include <fstream>   //For file hadling
#include <cstdlib>   //for using exixt(0)when user wants to exit the program
#include <windows.h> //To use sleep function in loading screen
using namespace std;
// Data Structers
const int TotalStudents = 50;
string usernameA[TotalStudents];
string passwordA[TotalStudents];
string rolesA[TotalStudents];
string guardianA[TotalStudents];
int roomA[TotalStudents];
int feePaidA[TotalStudents];
bool messPlanA[TotalStudents];
string complaintA[TotalStudents];
string emergencyContactA[TotalStudents];
string loginusername = " ";
int countstudents = 0;
// Functions
string PrintAdminMenu()
{
   system("cls");
   cout << "\n==================================================\n";
   cout << "              HOSTEL MANAGEMENT SYSTEM            \n";
   cout << "==================================================\n";
   cout << "                  ADMIN MAIN MENU                 \n";
   cout << "--------------------------------------------------\n";
   cout << " 1. Student Management\n";
   cout << " 2. Room Management\n";
   cout << " 3. Mess & Fee System\n";
   cout << " 4. Complaints & Contacts\n";
   cout << " 5. Logout\n";
   cout << "==================================================\n";
   cout << "Enter your option (1-5): ";

   string option;
   cin >> option;
   return option;
}
char PrintStudentMenu()
{
   system("cls");
   cout << "\n==================================================\n";
   cout << "              HOSTEL MANAGEMENT SYSTEM            \n";
   cout << "==================================================\n";
   cout << "                 STUDENT MAIN MENU                \n";
   cout << "--------------------------------------------------\n";
   cout << " 1. View My Info\n";
   cout << " 2. Check Room Status\n";
   cout << " 3. Submit Complaint\n";
   cout << " 4. Check Fee Status\n";
   cout << " 5. Check Mess Plan\n";
   cout << " 6. Logout\n";
   cout << "==================================================\n";
   cout << "Enter your option (1-6): ";

   char option;
   cin >> option;
   return option;
}
// file handling in CSV format
void SaveData()
{
   fstream file("Hostel_data.txt", ios::out);
   if (!file)
   {
      cerr << "Error: Could not open file for saving.\n";
      return;
   }

   for (int i = 0; i < countstudents; i++)
   {
      file << usernameA[i] << ","
           << passwordA[i] << ","
           << rolesA[i] << ","
           << guardianA[i] << ","
           << roomA[i] << ","
           << feePaidA[i] << ","
           << (messPlanA[i] ? "Yes" : "No") << ","
           << emergencyContactA[i] << ","
           << complaintA[i] << "\n";
   }

   file.close();
   cout << "Data saved successfully.\n";
}
string getField(string record, int field) // to get record of one particular field using commas
{
   int commacount = 1;
   string item = "";
   for (int x = 0; x < record.length(); x++)
   {
      if (record[x] == ',')
      {
         commacount++;
      }
      else if (commacount == field)
      {
         item = item + record[x];
      }
   }
   return item;
}
void LoadData() // uses getfield to parse values
{
   fstream file("Hostel_data.txt", ios::in);
   if (!file)
   {
      cout << "Data file not found. Starting fresh...\n";
      return;
   }

   string line;
   countstudents = 0;

   while (getline(file, line) && countstudents < TotalStudents)
   {
      usernameA[countstudents] = getField(line, 1);
      passwordA[countstudents] = getField(line, 2);
      rolesA[countstudents] = getField(line, 3);
      guardianA[countstudents] = getField(line, 4);
      roomA[countstudents] = stoi(getField(line, 5));
      feePaidA[countstudents] = stoi(getField(line, 6));

      string messValue = getField(line, 7);
      messPlanA[countstudents] = (messValue == "Yes" || messValue == "yes");

      emergencyContactA[countstudents] = getField(line, 8);
      complaintA[countstudents] = getField(line, 9);

      countstudents++;
   }

   file.close();
}
void SortStudentsByRoom()
{
   for (int i = 0; i < countstudents - 1; i++)
   {
      for (int j = 0; j < countstudents - i - 1; j++)
      {
         // Only sort students (not admins) and skip unassigned rooms
         if (rolesA[j] == "student" && rolesA[j + 1] == "student" && roomA[j] > roomA[j + 1])
         {
            swap(usernameA[j], usernameA[j + 1]);
            swap(passwordA[j], passwordA[j + 1]);
            swap(rolesA[j], rolesA[j + 1]);
            swap(guardianA[j], guardianA[j + 1]);
            swap(roomA[j], roomA[j + 1]);
            swap(feePaidA[j], feePaidA[j + 1]);
            swap(messPlanA[j], messPlanA[j + 1]);
            swap(emergencyContactA[j], emergencyContactA[j + 1]);
            swap(complaintA[j], complaintA[j + 1]);
         }
      }
   }
   cout << "Students sorted by room number successfully!\n";
}
string who()
{

   string username;
   cout << "Enter username(or type exit to close the program)" << endl;
   cin >> username;
   if (username == "exit")
   {
      cout << "Exiting program..." << endl;
      exit(0); // Terminates the program
   }
   string password;
   cout << "Enter password" << endl;
   cin >> password;
   for (int i = 0; i < TotalStudents; i++)
   {
      if (usernameA[i] == username && passwordA[i] == password)
      {
         loginusername = username;
         return rolesA[i];
      }
   }
   loginusername = " ";
   return "wrong";
}
void adduser(string username, string password, string role)
{
   if (countstudents < TotalStudents)
   {
      usernameA[countstudents] = username;
      passwordA[countstudents] = password;
      rolesA[countstudents] = role;
      countstudents++;
   }
   else
   {
      cout << "No more space to enter new students";
   }
}
void clearscreen()
{
   cout << "Press any key to continue" << endl;
   cin.clear();            // Clears previus input errors
   cin.ignore(1000, '\n'); // ignores input buffer
   cin.get();              // reads one character from input buffer
   system("cls");          // clears screen
}
void AddStudentInfo()
{
   string username, password;
   cout << "Enter students username: ";
   cin >> username;
   cout << "Enter the password: ";
   cin >> password;
   adduser(username, password, "student");
   cout << "Student added! " << endl;
   SaveData();
}
void AddGuardianName()
{
   string username;
   cout << " Enter username ";
   cin >> username;
   for (int i = 0; i < countstudents; i++)
   {
      if (usernameA[i] == username)
      {
         cout << "Enter Guardian Name" << endl;
         cin.ignore();
         getline(cin, guardianA[i]);
         cout << "Guardian name saved!" << endl;
         SaveData();
         return;
      }
   }

   cout << "Students not found" << endl;
}
void ViewAllStudents()
{
   int studentCount = 0;
   cout << "\n======All Students=========\n";
   for (int i = 0; i < countstudents; i++)
   {
      if (rolesA[i] == "admin")
      {
         continue; // skip admin users
      }

      studentCount++;

      cout << "Student #" << studentCount << endl;
      cout << "Username: " << usernameA[i] << endl;
      cout << "Role: " << rolesA[i] << endl;
      if (!guardianA[i].empty())
      {
         cout << " Guardian: " << guardianA[i] << endl;
      }
      if (roomA[i] != 0)
      {
         cout << " Room Number: " << roomA[i] << endl;
      }
      cout << "Fee Paid: " << feePaidA[i] << "/10000" << endl;
      cout << "Mess Plan: ";
      if (messPlanA[i])
         cout << "Yes" << endl;
      else
         cout << "No" << endl;

      if (!emergencyContactA[i].empty())
      {
         cout << "Emergency Contact: " << emergencyContactA[i] << endl;
      }

      if (!complaintA[i].empty())
      {
         cout << "Complaint: " << complaintA[i] << endl;
      }

      cout << "----------------------------------\n";
   }

   if (countstudents == 0)
   {
      cout << "No students registered yet.\n";
   }

   cout << "Press any key to continue...\n";
}
// Admin assigns room number
void AssignRoomNumber()
{
   string username;
   cout << "Enter username: ";
   cin >> username;
   for (int i = 0; i < countstudents; i++)
   {
      if (usernameA[i] == username)
      {
         int room;
         cout << "Enter Room Number: " << endl;
         cin >> room;
         for (int j = 0; j < countstudents; j++)
         {
            if (roomA[j] == room)
            {
               cout << "Room " << room << " is already assigned to another student.\n";
               return;
            }
         }
         if (room < 1 || room >= 100)
         {
            cout << "Invalid room number. Enter room number between 1 to 99" << endl;
            return;
         }
         roomA[i] = room;
         SaveData();
         SortStudentsByRoom();
         cout << "Room " << room << " assigned to " << username << " successfully!\n";
         return;
      }
   }

   cout << "Student Not found" << endl;
}
void CheckRoomAvailaibility()
{
   bool used[100] = {false};
   for (int i = 0; i < countstudents; i++)
   {
      if (roomA[i] >= 1 && roomA[i] < 100)
      {
         used[roomA[i]] = true;
      }
   }
   cout << "Available rooms(1-99): ";
   for (int i = 1; i < 100; i++) // prints all room numbers that are not assigned yet
   {
      if (!used[i])
      {
         cout << i << " ";
      }
   }
   cout << endl;
}
void ViewRoommates()
{
   bool found = false;
   int room;
   cout << "Enter Room Number :" << endl;
   cin >> room;
   for (int i = 0; i < countstudents; i++)
   {
      if (roomA[i] == room)
      {
         cout << "Username: " << usernameA[i] << endl;
         found = true;
      }
   }
   if (!found)
   {
      cout << "No students assigned to room number: " << room << endl;
   }
}
void enterfee()
{
   string username;
   cout << "Enter username: ";
   cin >> username;
   for (int i = 0; i < countstudents; i++)
   {
      if (usernameA[i] == username)
      {
         int fee;
         cout << "Enter Fee paid(Max 10,000): " << endl;
         cin >> fee;
         if (fee < 0 || fee > 10000)
         {
            cout << "Invalid amount fee should be between 0 to 10,000" << endl;
            return;
         }
         feePaidA[i] = fee;
         SaveData();
         cout << " fee updated! " << endl;
         return;
      }
   }
   cout << "Student Not found: ";
}
void ApplyMessPlan()
{
   string username, reply;
   cout << " Enter student username: ";
   cin >> username;
   for (int i = 0; i < countstudents; i++)
   {
      if (usernameA[i] == username)
      {
         cout << "Applied for Mess plan (Yes or NO): " << endl;
         cin >> reply;
         messPlanA[i] = (reply == "Yes" || reply == "yes"); // boolean comparison expression
         cout << "Mess Plan Updated" << endl;
         SaveData();
         return;
      }
   }

   cout << "Student not found";
}
void DeleteStudentRecord()
{
   string username;
   cout << "Enter the username of the student to delete: ";
   cin >> username;
   bool found = false;

   for (int i = 0; i < countstudents; i++)
   {
      if (usernameA[i] == username)
      {
         found = true;
         // Shift all data one step back
         for (int j = i; j < countstudents - 1; j++)
         {
            usernameA[j] = usernameA[j + 1];
            passwordA[j] = passwordA[j + 1];
            rolesA[j] = rolesA[j + 1];
            guardianA[j] = guardianA[j + 1];
            roomA[j] = roomA[j + 1];
            feePaidA[j] = feePaidA[j + 1];
            messPlanA[j] = messPlanA[j + 1];
            emergencyContactA[j] = emergencyContactA[j + 1];
            complaintA[j] = complaintA[j + 1];
         }
         countstudents--;
         SaveData();
         cout << "Student record deleted successfully!" << endl;
         return;
      }
   }
   if (!found)
   {
      cout << "Student with username '" << username << "' not found." << endl;
   }
}

void AddEmergencyContactInfo()
{
   string username, contact;
   cout << "Enter students username: ";
   cin >> username;
   for (int i = 0; i < countstudents; i++)
   {
      if (usernameA[i] == username)
      {
         cout << "Add Emergency Contact Number: " << endl;
         cin >> contact;
         emergencyContactA[i] = contact;
         cout << "Contact Updated" << endl;
         SaveData();
         return;
      }
   }

   cout << "Student not found" << endl;
}
void RegisterComplaint()
{
   string username;
   cout << "Enter students username: ";
   cin >> username;
   for (int i = 0; i < countstudents; i++)
   {
      if (usernameA[i] == username)
      {
         cout << "Enter complaint: " << endl;
         cin.ignore();
         getline(cin, complaintA[i]);
         cout << "Complaint Regestred" << endl;
         SaveData();
         return;
      }
   }

   cout << "Student not found" << endl;
}
void ViewStudents()
{
   for (int i = 0; i < countstudents; i++)
   {
      if (usernameA[i] == loginusername)
      {
         cout << "Username: " << usernameA[i] << endl;
         if (!guardianA[i].empty())
         {
            cout << "Guardian: " << guardianA[i] << endl;
         }
         if (!rolesA[i].empty())
         {
            cout << "Roles: " << rolesA[i] << endl;
         }
         if (!emergencyContactA[i].empty())
         {
            cout << "Emergency Contact: " << emergencyContactA[i] << endl;
         }
         return;
      }
   }
   cout << "Student Not found" << endl;
}
void CheckRoomStatus()
{
   for (int i = 0; i < countstudents; i++)
   {
      if (usernameA[i] == loginusername)
      {
         if (roomA[i] != 0)
         {
            cout << "You are assigned to room number: " << roomA[i] << endl;
         }
         else
         {
            cout << "No room assigned Yet" << endl;
         }
         return;
      }
   }
   cout << "Student Not found" << endl;
}
void SubmitComplaint()
{
   for (int i = 0; i < countstudents; i++)
   {
      if (usernameA[i] == loginusername)
      {
         cout << "Enter your Complaint: " << endl;
         cin.ignore();
         getline(cin, complaintA[i]);
         cout << "Complaint Registered" << endl;
         SaveData();
         return;
      }
   }

   cout << "Student Not found" << endl;
}
void FeeStatus()
{
   for (int i = 0; i < countstudents; i++)
   {
      if (usernameA[i] == loginusername)
      {
         cout << "Fee Paid: " << feePaidA[i] << " /10,000" << endl;
         if (feePaidA[i] >= 10000)
         {
            cout << " Status: Fee Paid Completely" << endl;
         }
         else
         {
            cout << "Status: Pending Balance" << endl;
         }
         return;
      }
   }
   cout << "Student Not found" << endl;
}
void messStatus()
{
   for (int i = 0; i < countstudents; i++)
   {
      if (usernameA[i] == loginusername)
      {
         cout << "Mess Plan: " << messPlanA[i] << endl;
         if (messPlanA[i])
         {
            cout << " Status: Enrolled" << endl;
         }
         else
         {
            cout << "Status: Not Enrolled" << endl;
         }
         return;
      }
   }
   cout << "Student Not found" << endl;
}
void initializeData()
{
   for (int i = 0; i < TotalStudents; i++)
   {
      roomA[i] = 0;
      feePaidA[i] = 0;
      messPlanA[i] = false;
      complaintA[i] = "";
      guardianA[i] = "";
      emergencyContactA[i] = "";
   }
}
void loadingScreen()
{
   cout << "Loading";
   for (int i = 0; i < 5; i++)
   {
      cout << ".";
      Sleep(500);
   }
   cout << endl;
}


void StudentManagementMenu()
{
   string choice;
   while (true)
   {
      system("cls");
      cout << "=========== Student Management Menu ===========\n";
      cout << "1. Add New Student\n";
      cout << "2. View All Students\n";
      cout << "3. Delete Student Record\n";
      cout << "4. Sort Students by Room\n";
      cout << "5. Back to Main Menu\n";
      cout << "===============================================\n";
      cout << "Choose an option: ";
      cin >> choice;

      if (choice == "1")
      {
         AddStudentInfo();
      }
      else if (choice == "2")
      {
         ViewAllStudents();
      }
      else if (choice == "3")
      {
         DeleteStudentRecord();
      }
      else if (choice == "4")
      {
         SortStudentsByRoom();
         ViewAllStudents();
      }
      else if (choice == "5")
      {
         break;
      }
      else
      {
         cout << "Invalid option. Try again.\n";
      }
      clearscreen();
   }
}
void RoomManagementMenu()
{
   string choice;
   while (true)
   {
      system("cls");
      cout << "============= Room Management Menu =============\n";
      cout << "1. Assign Room Number\n";
      cout << "2. Check Room Availability\n";
      cout << "3. View Roommates\n";
      cout << "4. Back to Main Menu\n";
      cout << "===============================================\n";
      cout << "Choose an option: ";
      cin >> choice;

      if (choice == "1")
      {
         AssignRoomNumber();
      }
      else if (choice == "2")
      {
         CheckRoomAvailaibility();
      }
      else if (choice == "3")
      {
         ViewRoommates();
      }
      else if (choice == "4")
      {
         break;
      }
      else
      {
         cout << "Invalid option. Try again.\n";
      }
      clearscreen();
   }
}
void MessFeeMenu()
{
   string choice;
   while (true)
   {
      system("cls");
      cout << "============= Mess & Fee Management ============\n";
      cout << "1. Enter Fee Paid\n";
      cout << "2. Apply for Mess Plan\n";
      cout << "3. Back to Main Menu\n";
      cout << "===============================================\n";
      cout << "Choose an option: ";
      cin >> choice;

      if (choice == "1")
      {
         enterfee();
      }
      else if (choice == "2")
      {
         ApplyMessPlan();
      }
      else if (choice == "3")
      {
         break;
      }
      else
      {
         cout << "Invalid option. Try again.\n";
      }
      clearscreen();
   }
}
void ContactComplaintMenu()
{
   string choice;
   while (true)
   {
      system("cls");
      cout << "======== Emergency Contact & Complaints ========\n";
      cout << "1. Add Emergency Contact Number\n";
      cout << "2. Register Complaint\n";
      cout << "3. Back to Main Menu\n";
      cout << "===============================================\n";
      cout << "Choose an option: ";
      cin >> choice;

      if (choice == "1")
      {
         AddEmergencyContactInfo();
      }
      else if (choice == "2")
      {
         RegisterComplaint();
      }
      else if (choice == "3")
      {
         break;
      }
      else
      {
         cout << "Invalid option. Try again.\n";
      }
      clearscreen();
   }
}

int main()
{
   cout << " ====================================" << endl;
   cout << " Welcome to Hostel Management System " << endl;
   cout << " ====================================" << endl;
   loadingScreen();
   initializeData();
   LoadData();
   if (countstudents == 0)
   {
      adduser("admin", "123", "admin");
      adduser("ali", "123", "student");
   }
   while (true)
   {

      string role = who();
      if (role == "admin")
      {
         string choice;
         while (true)
         {
            choice = PrintAdminMenu();
            if (choice == "1")
            {
               StudentManagementMenu();
            }
            else if (choice == "2")
            {
               RoomManagementMenu();
            }
            else if (choice == "3")
            {
               MessFeeMenu();
            }
            else if (choice == "4")
            {
               ContactComplaintMenu();
            }
            else if (choice == "5")
            {
               cout << "Logging out...\n";
               SaveData();
               break;
            }

            else
            {
               cout << "Invalid Choice" << endl;
            }
            clearscreen();
         }
      }
      else if (role == "student")
      {

         while (true)
         {
            char choice = PrintStudentMenu();
            if (choice == '1')
            {
               ViewStudents();
            }
            else if (choice == '2')
            {
               CheckRoomStatus();
            }
            else if (choice == '3')
            {
               SubmitComplaint();
            }
            else if (choice == '4')
            {
               FeeStatus();
            }
            else if (choice == '5')
            {
               messStatus();
            }
            else if (choice == '6')
            {
               cout << "Logging out...\n";
               cout << "Successfully logged out. Goodbye!" << endl;
               SaveData();
               break;
            }
            else
            {
               cout << "Invalid Choice" << endl;
            }
            clearscreen();
         }
      }
      else
      {
         cout << "Invalid login credentials" << endl;
      }
   }
   SaveData();
   return 0;
}
