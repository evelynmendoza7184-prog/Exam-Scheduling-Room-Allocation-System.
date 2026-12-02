#include <iostream>
 #include <string>
 using namespace std;

 const int MAX_ROOMS = 5;
 const int MAX_EXAMS = 10;
 const int MAX_SLOTS = 4;


 string roomName[MAX_ROOMS] = {"Room A", "Room B", "Room C", "Room D",
"RoomE"};
 int roomCapacity[MAX_ROOMS] = {30, 50, 80, 120, 200};

 bool roomBooked[MAX_ROOMS][MAX_SLOTS] = {false};


 string examName[MAX_EXAMS];
 int examStudents[MAX_EXAMS];
 int examSlot[MAX_EXAMS];
 int examRoom[MAX_EXAMS];
 int examCount = 0;


 const int MAX_STUDENTS = 100;
 bool studentSlot[MAX_STUDENTS + 1][MAX_SLOTS] = {false};

 string slotLabel[MAX_SLOTS] = {
 "Slot 1 (8:00-10:00)", "Slot 2 (10:30-12:30)",
 "Slot 3 (13:00-15:00)", "Slot 4 (15:30-17:30)"};

 void showSlots() {
 for (int i = 0; i < MAX_SLOTS; i++)
 cout << i + 1 << ". " << slotLabel[i] << endl;
 }

 void addExam() {
 if (examCount >= MAX_EXAMS) {
 cout << "Exam limit reached.\n";
 return;
 }

 string name;
 int students, slot;

 cout << "Exam name (no spaces): ";
 cin >> name;
 cout << "Number of students: ";
 cin >> students;

 if (students <= 0) {
 cout << "Invalid number of students.\n";
 return;
 }

 showSlots();
 cout << "Choose time slot (1-" << MAX_SLOTS << "): ";
 cin >> slot;

 if (slot < 1 || slot > MAX_SLOTS) {
 cout << "Invalid time slot.\n";
 return;
 }
 slot--;


 int chosen = -1;
 for (int r = 0; r < MAX_ROOMS; r++) {
 if (roomCapacity[r] >= students) {
 if (roomBooked[r][slot] == false) {
 chosen = r;
 break;
 }
 }
 }

 if (chosen == -1) {
 cout << "No available room with enough capacity in this slot.\n";
 return;
 }


 int numEnrolled;
 cout << "How many students to register for conflict check (0 to skip): ";
 cin >> numEnrolled;

 int ids[MAX_STUDENTS];
 bool conflict = false;

 for (int i = 0; i < numEnrolled && i < MAX_STUDENTS; i++) {
 cout << "Student ID #" << i + 1 << " (1-" << MAX_STUDENTS << "): ";
 cin >> ids[i];

 if (ids[i] < 1 || ids[i] > MAX_STUDENTS) {
 cout << "Invalid ID, skipped.\n";
 ids[i] = -1;
 } else if (studentSlot[ids[i]][slot] == true) {
 cout << "CONFLICT: Student " << ids[i]
 << " already has an exam in " << slotLabel[slot] << endl;
 conflict = true;
 }
 }
 if (conflict) {
 cout << "Exam NOT scheduled due to time-slot conflict(s).\n";
return;
 }


 for (int i = 0; i < numEnrolled && i < MAX_STUDENTS; i++) {
 if (ids[i] != -1)
 studentSlot[ids[i]][slot] = true;
 }

 roomBooked[chosen][slot] = true;
examName[examCount] = name;
 examStudents[examCount] = students;
examSlot[examCount] = slot;
examRoom[examCount] = chosen;
examCount++;

cout << "Exam scheduled in " << roomName[chosen]
 << " at " << slotLabel[slot] << endl;
 }

void showSchedule() {
 if (examCount == 0) {
 cout << "No exams scheduled yet.\n";
 return;
 }
 cout << "\n--- EXAM SCHEDULE ---\n";
 for (int i = 0; i < examCount; i++) {
cout << examName[i] << " | Students: " << examStudents[i]
 << " | " << slotLabel[examSlot[i]]
 << " | " << roomName[examRoom[i]]
 << " (cap " << roomCapacity[examRoom[i]] << ")\n";
 }
 }

 int main() {
 int choice;
 do {
 cout << "\n=== Exam Scheduling & Room Allocation ===\n";
 cout << "1. Add exam\n2. View schedule\n3. Exit\nChoice: ";
 cin >> choice;

 if (choice == 1) {
 addExam();
 } else if (choice == 2) {
 showSchedule();
 } else if (choice == 3) {
 cout << "Goodbye!\n";
 } else {
 cout << "Invalid choice.\n";
 }
 } while (choice != 3);

 return 0;
 }
