// HOSTEL MANAGEMENT SYSTEM - PF Lab Project
// Muhammad Rayaan Khan (260201099): Login, Students, Rooms, File Handling
// Faisal (260201102): Fees, Visitors, Complaints, Reports
// Raylib GUI: bash run_beginner.sh
// Section 1: Classes and file handling; Section 2: Hostel rules; Section 3: GUI
#include "raylib.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <cmath>
#include <cstdio>
#include <cerrno>
using namespace std;
// Har line ek field hai. Windows ki file mein extra carriage return hatao.
bool readLine(ifstream& file, string& text) {
    if (!getline(file, text)) return false;
    if (!text.empty() && text.back() == '\r') text.pop_back();
    return !text.empty();
}
// GUI se number bhi text ki form mein aata hai. 2abc ko 2 nahi maanna.
int readCapacity(string text) {
    istringstream input(text);
    int capacity;
    char extra;
    if (!(input >> capacity) || input >> extra || capacity <= 0) return 0;
    return capacity;
}
// Ghalat amount ke liye -1. Valid amount ko do decimal places tak rakho.
double readAmount(string text) {
    istringstream input(text);
    double value;
    char extra;
    if (!(input >> value) || input >> extra) return -1;
    if (!isfinite(value) || value < 0 || value > 10000000000.0) return -1;
    double paisa = round(value * 100);
    if (abs(value * 100 - paisa) > 0.0005) return -1;
    return paisa / 100;
}
// Receipt aur table mein 50 ko 50.00 likho.
string money(double amount) {
    ostringstream output;
    output << fixed << setprecision(2) << amount;
    return output.str();
}
// User ka constructor demo login ki values set karta hai.
class User {
private:
    string username = "admin", password = "admin123";
public:
    bool checkLogin(string u, string p) { return u == username && p == password; }
};
// Student ki details edit karne par uska ID aur room change nahi hota.
class Student {
private:
    string id, name, fatherName, phone;
    string roomNo = "NONE";
public:
    void edit(string n, string f, string p) {
        name = n; fatherName = f; phone = p;
    }
    void setup(string i, string n, string f, string p) {
        id = i; edit(n, f, p);
    }
    string getId()         { return id; }
    string getName()       { return name; }
    string getFatherName() { return fatherName; }
    string getPhone()      { return phone; }
    string getRoomNo()     { return roomNo; }
    void setRoomNo(string r) { roomNo = r; }
    vector<string> data() { return {id,name,fatherName,phone,roomNo}; }
    bool load(ifstream& file) {
        return readLine(file, id) && readLine(file, name) && readLine(file, fatherName)
            && readLine(file, phone) && readLine(file, roomNo);
    }
};
// Room mein beds ki tadaad store hoti hai. Occupancy students se count hogi.
class Room {
private:
    string roomNo;
    int capacity = 0;
public:
    void setup(string r, int c) { roomNo = r; capacity = c; }
    string getRoomNo() { return roomNo; }
    int getCapacity()  { return capacity; }
    vector<string> data() { return {roomNo,to_string(capacity)}; }
    bool load(ifstream& file) {
        string text;
        if (!readLine(file, roomNo) || !readLine(file, text)) return false;
        capacity = readCapacity(text);
        return capacity > 0;
    }
};
// Ek student aur ek month ka ek bill. Baqaya dobara calculate hota hai.
class Fee {
private:
    string studentId, month;
    double total = 0, paid = 0;
public:
    void setup(string id, string m, double t) {
        studentId = id; month = m;
        total = t; paid = 0;
    }
    string getStudentId() { return studentId; }
    string getMonth()     { return month; }
    double getTotal()     { return total; }
    double getPaid()      { return paid; }
    double getDue() { return round((total - paid) * 100) / 100; }
    void addPayment(double amount) { paid = round((paid + amount) * 100) / 100; }
    vector<string> data() { return {studentId,month,money(total),money(paid)}; }
    bool load(ifstream& file) {
        string t, p;
        if (!readLine(file, studentId) || !readLine(file, month)) return false;
        if (!readLine(file, t) || !readLine(file, p)) return false;
        total = readAmount(t);
        paid = readAmount(p);
        return total > 0 && paid >= 0 && paid <= total;
    }
};
// visitorId ek visit ka unique ID hai. studentId batata hai kis se milne aaye.
class Visitor {
private:
    string visitorId, studentId, name, relation, date;
public:
    void setup(string v, string s, string n, string r, string d) {
        visitorId = v; studentId = s;
        name = n; relation = r; date = d;
    }
    string getVisitorId() { return visitorId; }
    string getStudentId() { return studentId; }
    string getName()      { return name; }
    string getRelation()  { return relation; }
    string getDate()      { return date; }
    vector<string> data() { return {visitorId,studentId,name,relation,date}; }
    bool load(ifstream& file) {
        return readLine(file, visitorId) && readLine(file, studentId)
            && readLine(file, name) && readLine(file, relation) && readLine(file, date);
    }
};
// Nayi complaint Pending hoti hai. Warden baad mein status badalta hai.
class Complaint {
private:
    string id, studentId, description, status;
public:
    void setup(string i, string s, string d) {
        id = i; studentId = s;
        description = d; status = "Pending";
    }
    string getId()          { return id; }
    string getStudentId()   { return studentId; }
    string getDescription() { return description; }
    string getStatus()      { return status; }
    void setStatus(string s) { status = s; }
    vector<string> data() { return {id,studentId,description,status}; }
    bool load(ifstream& file) {
        return readLine(file, id) && readLine(file, studentId)
            && readLine(file, description) && readLine(file, status);
    }
};
// Program chal raha ho to data in paanch vectors mein hota hai.
vector<Student> students;
vector<Room> rooms;
vector<Fee> fees;
vector<Visitor> visitors;
vector<Complaint> complaints;

// Record ki fields file aur screen dono mein use hoti hain.
int recordCount(int type) {
    if (type==0) return students.size();
    if (type==1) return rooms.size();
    if (type==2) return fees.size();
    if (type==3) return visitors.size();
    return complaints.size();
}
vector<string> recordData(int type,int i) {
    if (type==0) return students[i].data();
    if (type==1) return rooms[i].data();
    if (type==2) return fees[i].data();
    if (type==3) return visitors[i].data();
    return complaints[i].data();
}

// RAYAAN | Paanch files ka format aur class save/load methods wohi hain.
string fileProblem;
string fileNames[5] = {"students.txt","rooms.txt","fees.txt","visitors.txt","complaints.txt"};
bool loadAll() {
    students.clear(); rooms.clear(); fees.clear(); visitors.clear(); complaints.clear();
    for (int i=0;i<5;i++) {
        fileProblem=fileNames[i];
        ifstream file(fileProblem);
        if (!file && errno!=ENOENT) return false;
        while (file.peek()!=EOF) {
            if (i==0) {
                Student item; if (!item.load(file)) return false;
                students.push_back(item);
            } else if (i==1) {
                Room item; if (!item.load(file)) return false;
                rooms.push_back(item);
            } else if (i==2) {
                Fee item; if (!item.load(file)) return false;
                fees.push_back(item);
            } else if (i==3) {
                Visitor item; if (!item.load(file)) return false;
                visitors.push_back(item);
            } else {
                Complaint item; if (!item.load(file)) return false;
                complaints.push_back(item);
            }
        }
        if (file.bad()) return false;
    }
    fileProblem="";
    return true;
}
// Sirf badli hui file save karo. Temporary file purani copy ko safe rakhti hai.
string saveFile(int choice) {
    string path = fileNames[choice], temp = path + ".tmp";
    ofstream file(temp);
    for (int i=0;i<recordCount(choice);i++) {
        vector<string> row=recordData(choice,i);
        for (int j=0;j<(int)row.size();j++) file << row[j] << "\n";
    }
    file.close();
    if (file.good() && rename(temp.c_str(), path.c_str()) == 0) return "";
    if (!loadAll()) return "Cannot reload " + fileProblem;
    return "Could not save " + path;
}
string saveStudents() { return saveFile(0); }
string saveRooms() { return saveFile(1); }
string saveFees() { return saveFile(2); }
string saveVisitors() { return saveFile(3); }
string saveComplaints() { return saveFile(4); }

// 1. STUDENTS | RAYAAN ------------------------------------------------------------
// Linear search: ID milay to index, warna -1. Index 0 bhi valid hai.
int findStudent(string id) {
    for (int i = 0; i < (int)students.size(); i++)
        if (students[i].getId() == id) return i;
    return -1;
}
// Naye student ka room shuru mein NONE hota hai.
string addStudent(string id, string name, string fatherName, string phone) {
    if (findStudent(id) != -1) return "Student ID already exists.";
    Student s;
    s.setup(id, name, fatherName, phone);
    students.push_back(s);
    return saveStudents();
}
// Sirf name, father name aur phone edit karo.
string editStudent(string id, string name, string fatherName, string phone) {
    int i = findStudent(id);
    if (i == -1) return "Student not found.";
    students[i].edit(name, fatherName, phone);
    return saveStudents();
}
// Room khaali karne ke baad hi student delete kar sakte hain.
string deleteStudent(string id) {
    int i = findStudent(id);
    if (i == -1) return "Student not found.";
    if (students[i].getRoomNo() != "NONE") return "Vacate the room first.";
    students.erase(students.begin() + i);
    return saveStudents();
}

// 2. ROOMS | RAYAAN ---------------------------------------------------------------
// Room number ko vector ke index mein convert karo.
int findRoom(string roomNo) {
    for (int i = 0; i < (int)rooms.size(); i++)
        if (rooms[i].getRoomNo() == roomNo) return i;
    return -1;
}
// Jitne students ka room number match ho, utne beds occupied hain.
int countOccupants(string roomNo) {
    int count = 0;
    for (int i = 0; i < (int)students.size(); i++)
        if (students[i].getRoomNo() == roomNo) count++;
    return count;
}
// Room number unique ho aur kam az kam ek bed ho.
string addRoom(string roomNo, int capacity) {
    if (roomNo == "NONE" || findRoom(roomNo) != -1) return "Choose another room number.";
    if (capacity <= 0) return "Beds must be a positive whole number.";
    Room r;
    r.setup(roomNo, capacity);
    rooms.push_back(r);
    return saveRooms();
}
// Room ki teen operations same student aur room checks share karti hain.
string changeRoom(string id, string roomNo, string operation) {
    int i = findStudent(id);
    if (i == -1) return "Student not found.";
    string oldRoom = students[i].getRoomNo();
    if (operation == "Allot" && oldRoom != "NONE") return "Use Transfer room.";
    if (operation != "Allot" && oldRoom == "NONE") return "No room assigned.";
    if (operation != "Vacate") {
        int j = findRoom(roomNo);
        if (j == -1) return "Room not found.";
        if (oldRoom == roomNo) return "Choose a different room.";
        if (countOccupants(roomNo) >= rooms[j].getCapacity()) return "Room is full.";
    }
    students[i].setRoomNo(roomNo);
    return saveStudents();
}
string allotRoom(string id,string roomNo) { return changeRoom(id,roomNo,"Allot"); }
string transferRoom(string id,string newRoom) { return changeRoom(id,newRoom,"Transfer"); }
string vacateRoom(string id) { return changeRoom(id,"NONE","Vacate"); }

// 3. FEES | FAISAL -------------------------------------------------------
// Ek hi student ke mukhtalif months ke alag bills ho sakte hain.
int findFee(string id, string month) {
    for (int i = 0; i < (int)fees.size(); i++) {
        if (fees[i].getStudentId() == id && fees[i].getMonth() == month)
            return i;
    }
    return -1;
}
// Rs 5000 fee aur Rs 2000 payment ho to Rs 3000 baqi honge.
string recordPayment(string id, string month, double total, double payment) {
    // Step 1. Student aur amount check karo.
    if (findStudent(id) == -1) return "Student not found.";
    if (month.empty()) return "Enter the fee month.";
    if (total <= 0 || payment <= 0) return "Enter positive amounts with up to 2 decimals.";
    // Step 2. Pehli payment ho to naya bill banao. Warna purana bill dekho.
    int index = findFee(id, month);
    if (index == -1) {
        if (payment > total) return "Payment exceeds the monthly fee.";
        Fee f;
        f.setup(id, month, total);
        fees.push_back(f);
        index = (int)fees.size() - 1;
    } else {
        if (total != fees[index].getTotal()) return "Use the original monthly fee.";
        if (payment > fees[index].getDue()) return "Payment exceeds the balance.";
    }
    // Step 3. Amount pehle se paid paison mein jama karo aur file likho.
    fees[index].addPayment(payment);
    return saveFees();
}
// Outstanding only ka rule: positive balance ke bills dikhane hain.
bool isDefaulter(int index) { return fees[index].getDue() > 0; }

// 4. VISITORS AND COMPLAINTS | FAISAL ------------------------------------
// Har visit ki alag ID honi chahiye, chahe visitor wohi ho.
string addVisitor(string vid, string sid, string name, string relation, string date) {
    if (findStudent(sid) == -1) return "Student not found.";
    for (int i = 0; i < (int)visitors.size(); i++)
        if (visitors[i].getVisitorId() == vid) return "Visit ID already exists.";
    Visitor v;
    v.setup(vid, sid, name, relation, date);
    visitors.push_back(v);
    return saveVisitors();
}
// Complaint mil jaaye to uski position return karo.
int findComplaint(string id) {
    for (int i = 0; i < (int)complaints.size(); i++)
        if (complaints[i].getId() == id) return i;
    return -1;
}
// setup() nayi complaint ka status Pending rakhta hai.
string addComplaint(string id, string sid, string description) {
    if (findStudent(sid) == -1) return "Student not found.";
    if (findComplaint(id) != -1) return "Complaint ID already exists.";
    Complaint c;
    c.setup(id, sid, description);
    complaints.push_back(c);
    return saveComplaints();
}
// Existing complaint ka status badalna hai. Naya record add nahi hota.
string updateComplaint(string id, string status) {
    int i = findComplaint(id);
    if (i == -1) return "Complaint not found.";
    if (status != "Pending" && status != "In Progress" && status != "Resolved")
        return "Choose a valid status.";
    complaints[i].setStatus(status);
    return saveComplaints();
}

// 5. REPORTS | FAISAL ----------------------------------------------------
// & ka matlab reference hai. Function caller ki variables mein jawab rakhta hai.
void occupancyReport(long long& totalBeds, long long& occupied, long long& vacant) {
    totalBeds = 0;
    occupied = 0;
    for (int i = 0; i < (int)rooms.size(); i++)
        totalBeds += rooms[i].getCapacity();
    for (int i = 0; i < (int)students.size(); i++)
        if (students[i].getRoomNo() != "NONE") occupied++;
    vacant = totalBeds - occupied;
}
// Sirf recorded bills ka paid aur due alag alag jama karo.
void feeCollectionReport(double& collected, double& outstanding) {
    collected = 0;
    outstanding = 0;
    for (int i = 0; i < (int)fees.size(); i++) {
        collected += fees[i].getPaid();
        outstanding += fees[i].getDue();
    }
}
// Dashboard par Pending aur In Progress dono count hote hain.
int openComplaints() {
    int count = 0;
    for (int i = 0; i < (int)complaints.size(); i++)
        if (complaints[i].getStatus() != "Resolved") count++;
    return count;
}

// ===== SIMPLE RAYLIB GUI =====
Color navy={28,48,64,255}, teal={18,114,104,255}, bg={240,245,247,255};
string menus[6]={"Students","Rooms","Fees","Visitors","Complaints","Reports"};
int page=-1, focus=0, first=0, attempts=0;
string username,password,action,message,receipt,searchText,detail;
vector<string> labels,fields;
bool filtered=false,running=true;
Font uiFont;

// Ubuntu ka normal font use karo, Raylib pixel font ki jagah.
void loadUIFont() {
    string path="/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf";
    if (!FileExists(path.c_str())) path="/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf";
    uiFont=GetFontDefault();
    if (FileExists(path.c_str())) uiFont=LoadFontEx(path.c_str(),48,nullptr,0);
    SetTextureFilter(uiFont.texture,TEXTURE_FILTER_BILINEAR);
}

// RAYAAN | Button draw karo aur mouse click check karo.
void text(string s,int x,int y,int size=20,Color color=navy) {
    DrawTextEx(uiFont,s.c_str(),{(float)x,(float)y},size,1,color);
}
float textWidth(string s,int size) { return MeasureTextEx(uiFont,s.c_str(),size,1).x; }
bool button(string title,int x,int y,int w,int h) {
    Rectangle box={(float)x,(float)y,(float)w,(float)h};
    DrawRectangle(x,y,w,h,teal);
    text(title,x+10,y+(h-20)/2,20,WHITE);
    return CheckCollisionPointRec(GetMousePosition(),box) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
void textBox(string& value,int x,int y,int w,int id,bool secret=false) {
    Rectangle box={(float)x,(float)y,(float)w,38};
    if (CheckCollisionPointRec(GetMousePosition(),box) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) focus=id;
    if (focus==id) {
        for (int key=GetCharPressed();key!=0;key=GetCharPressed())
            if (key>=32 && key<=126 && value.size()<100) value+=(char)key;
        if (IsKeyPressed(KEY_BACKSPACE) && !value.empty()) value.pop_back();
    }
    DrawRectangle(x,y,w,38,WHITE);
    DrawRectangleLines(x,y,w,38,focus==id?teal:GRAY);
    string shown=secret?string(value.size(),'*'):value;
    while (!shown.empty() && textWidth(shown,20)>w-16) shown.erase(0,1);
    text(shown,x+8,y+8);
}
void changePage(int p) {
    page=p; first=0; filtered=false;
    action=message=receipt=searchText=detail=""; focus=-1;
}
void adminLogin() {
    text("HOSTEL MANAGEMENT SYSTEM",320,100,28);
    text("Username",330,190); textBox(username,330,220,420,0);
    text("Password",330,280); textBox(password,330,310,420,1,true);
    if (IsKeyPressed(KEY_TAB)) focus=1-focus;
    if (button("Sign in",330,375,420,42) || IsKeyPressed(KEY_ENTER)) {
        User admin;
        if (admin.checkLogin(username,password)) { attempts=0; changePage(0); }
        else {
            attempts++; password=""; focus=1;
            message="Incorrect login. Attempts left: "+to_string(3-attempts);
            if (attempts==3) page=6;
        }
    }
    text(message,330,440);
}
// Har operation ki fields ek hi form function banata hai.
void form(string name,vector<string> list) {
    action=name; labels=list;
    fields.assign(list.size(),"");
    focus=0; message="";
}
string saveForm() {
    for (int i=0;i<(int)fields.size();i++)
        if (fields[i].find_first_not_of(" \t")==string::npos) return "Complete all fields.";
    string id=fields[0];
    if (action=="Add student") return addStudent(id,fields[1],fields[2],fields[3]);
    if (action=="Edit student") return editStudent(id,fields[1],fields[2],fields[3]);
    if (action=="Delete student") return deleteStudent(id);
    if (action=="Add room") return addRoom(id,readCapacity(fields[1]));
    if (action=="Allot room") return allotRoom(id,fields[1]);
    if (action=="Transfer room") return transferRoom(id,fields[1]);
    if (action=="Vacate room") return vacateRoom(id);
    if (action=="Record payment") return recordPayment(id,fields[1],readAmount(fields[2]),readAmount(fields[3]));
    if (action=="Add visitor") return addVisitor(id,fields[1],fields[2],fields[3],fields[4]);
    if (action=="Add complaint") return addComplaint(id,fields[1],fields[2]);
    if (action=="Update complaint") return updateComplaint(id,fields[1]);
    return "Unknown action.";
}
// FAISAL | Receipt display aur printable text copy.
void showReceipt() {
    Fee f=fees[findFee(fields[0],fields[1])];
    receipt="Student: "+f.getStudentId()+"\nMonth: "+f.getMonth()+"\nTotal: Rs "+money(f.getTotal())+
        "\nReceived: Rs "+money(readAmount(fields[3]))+"\nPaid: Rs "+money(f.getPaid())+"\nDue: Rs "+money(f.getDue());
}
void drawForm() {
    text(action,235,30,26);
    for (int i=0;i<(int)fields.size();i++) {
        int y=85+i*86;
        text(labels[i],235,y); textBox(fields[i],235,y+25,800,i);
    }
    if (IsKeyPressed(KEY_TAB)) focus=(focus+1)%fields.size();
    text(message,235,540);
    if (button("Cancel",235,580,160,42)) { action=message=""; return; }
    if (button(action=="Delete student"?"Confirm delete":"Save",835,580,200,42)) {
        message=saveForm();
        if (message.empty()) {
            if (action=="Record payment") showReceipt();
            action=""; message="Saved successfully."; first=0;
        }
        if (!fileProblem.empty()) page=7;
    }
}
// Common record list: har record ki tamam fields naam ke sath.
string lower(string s) {
    for (int i=0;i<(int)s.size();i++) if (s[i]>='A' && s[i]<='Z') s[i]+=32;
    return s;
}
void showRecords(int type,int top) {
    vector<string> titles[5]={{"ID","Name","Father","Phone","Room"},{"Room","Beds","Occupied","Vacant"},
        {"Student","Month","Total","Paid","Due"},{"Visit ID","Student","Name","Relation","Date"},{"ID","Student","Description","Status"}};
    int count=0, width=820/titles[type].size();
    for (int j=0;j<(int)titles[type].size();j++) text(titles[type][j],235+j*width,top);
    for (int i=0;i<recordCount(type);i++) {
        vector<string> row=recordData(type,i);
        if (type==1) {
            int used=countOccupants(row[0]), vacant=rooms[i].getCapacity()-used;
            if (filtered && vacant<=0) continue;
            row.push_back(to_string(used)); row.push_back(to_string(vacant));
        }
        if (type==2) {
            if (filtered && !isDefaulter(i)) continue;
            row.push_back(money(fees[i].getDue()));
        }
        bool match=searchText.empty();
        for (int j=0;j<(int)row.size();j++)
            if (lower(row[j]).find(lower(searchText))!=string::npos) match=true;
        if (!match) continue;
        int pos=count++-first;
        if (pos<0 || pos>=7) continue;
        int y=top+32+pos*38;
        DrawRectangle(230,y-4,830,34,WHITE);
        for (int j=0;j<(int)row.size();j++) {
            string value=row[j];
            while (!value.empty() && textWidth(value,18)>width-10) value.pop_back();
            text(value,235+j*width,y,18);
        }
        Rectangle area={230.0f,(float)y-4,830.0f,34.0f};
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(),area)) {
            detail="";
            for (int j=0;j<(int)row.size();j++) {
                detail+=titles[type][j]+": "+row[j].substr(0,55)+"\n";
                if (row[j].size()>55) detail+=row[j].substr(55)+"\n";
            }
        }
    }
    if (first>0 && button("Previous",235,top+310,130,36)) first-=7;
    if (first+7<count && button("Next",925,top+310,130,36)) first+=7;
    text("Matching records: "+to_string(count),390,top+320);
}
void studentMenu() {
    if (button("Add student",235,75,170,40)) form("Add student",{"Student ID","Name","Father name","Phone"});
    if (button("Edit student",415,75,170,40)) form("Edit student",{"Student ID","New name","Father name","Phone"});
    if (button("Delete student",595,75,180,40)) form("Delete student",{"Student ID"});
}
void roomMenu() {
    if (button("Add room",235,75,160,40)) form("Add room",{"Room number","Beds"});
    if (button("Allot room",405,75,160,40)) form("Allot room",{"Student ID","Room number"});
    if (button("Transfer room",575,75,170,40)) form("Transfer room",{"Student ID","New room"});
    if (button("Vacate room",755,75,170,40)) form("Vacate room",{"Student ID"});
}
// FAISAL | Har fee payment ke liye same form: ID, month, total, payment.
void feeMenu() {
    if (button("Record payment",235,75,200,40)) form("Record payment",{"Student ID","Month (e.g. December-2026)","Monthly fee","Payment received"});
}
void visitorComplaintMenu() {
    if (page==3 && button("Add visitor",235,75,200,40)) form("Add visitor",{"Visit ID","Student ID","Name","Relation","Date"});
    if (page==4) {
        if (button("Add complaint",235,75,200,40)) form("Add complaint",{"Complaint ID","Student ID","Description"});
        if (button("Update complaint",445,75,220,40)) form("Update complaint",{"Complaint ID","Pending / In Progress / Resolved"});
    }
}
void reportsMenu() {
    long long beds,occupied,vacant; double collected,outstanding;
    occupancyReport(beds,occupied,vacant); feeCollectionReport(collected,outstanding);
    text("Beds: "+to_string(beds)+"    Occupied: "+to_string(occupied)+"    Vacant: "+to_string(vacant),235,75,22);
    text("Collected: Rs "+money(collected)+"    Outstanding: Rs "+money(outstanding),235,115,22);
    text("Defaulter report",235,165,23); filtered=true;
    showRecords(2,205);
}
void mainMenu() {
    DrawRectangle(0,0,210,720,navy);
    text("HOSTEL",20,30,28,WHITE);
    for (int i=0;i<6;i++)
        if (button(menus[i],15,90+i*60,180,44) && action.empty() && receipt.empty()) changePage(i);
    if (button("Sign out",15,650,180,44) && action.empty() && receipt.empty()) {
        changePage(-1); username=password=""; focus=0; return;
    }
    if (!action.empty()) { drawForm(); return; }
    if (!detail.empty()) {
        text("Record details",235,30,28); text(detail,235,100,18);
        if (button("Back",235,580,150,42)) detail="";
        return;
    }
    if (!receipt.empty()) {
        text("Fee receipt",235,30,28); text(receipt,235,95,22);
        if (button("Save receipt",235,380,200,42)) {
            ofstream file("receipts.txt",ios::app);
            file << receipt << "\n--------------------\n"; file.close();
            message=file.good()?"Receipt saved in receipts.txt":"Unable to save receipt.";
        }
        if (button("Done",455,380,150,42)) receipt="";
        text(message,235,450); return;
    }
    text(menus[page],235,30,28);
    if (page==5) { reportsMenu(); return; }
    if (page==0) studentMenu(); else if (page==1) roomMenu();
    else if (page==2) feeMenu(); else visitorComplaintMenu();
    text("Search",235,140); string old=searchText;
    textBox(searchText,315,130,320,99);
    if (old!=searchText) first=0;
    if (button("Show all",650,130,150,38)) { filtered=false; searchText=""; first=0; }
    if (page==1 || page==2)
        if (button(page==1?"Vacant only":"Defaulters",815,130,235,38)) { filtered=true; first=0; }
    showRecords(page,190);
    text(message,235,640);
}
int main() {
    InitWindow(1100,720,"Hostel Management System");
    if (!IsWindowReady()) return 1;
    loadUIFont();
    SetTargetFPS(60); SetExitKey(KEY_NULL);
    if (!loadAll()) page=7;
    while (!WindowShouldClose() && running) {
        BeginDrawing(); ClearBackground(bg);
        if (page==-1) adminLogin();
        else if (page>=6) {
            text(page==6?"Three incorrect login attempts.":"Cannot read "+fileProblem,230,300,22);
            if (button("Exit",450,350,200,45)) running=false;
        } else mainMenu();
        EndDrawing();
    }
    if (uiFont.texture.id != GetFontDefault().texture.id) UnloadFont(uiFont);
    CloseWindow();
    return 0;
}
