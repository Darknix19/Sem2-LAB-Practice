#include <iostream>
using namespace std;

class Member{
    private:
    const int ID;
    const string Name;
    const int Sessions;
    static int totalMembers;
    static int totalSessions;

    public:
    Member(int id, string n, int s) : ID(id), Name(n), Sessions(s) {
        totalMembers++;
        totalSessions += s;
    }

    void displayDetails() const {
        cout << "ID: " << ID << ", Name: " << Name << ", Sessions Attended: " << Sessions << endl;
    }

    int getSessions() const {
        return Sessions;
    }

    static void displayStats(){
        cout << "Total Members Registered: " << totalMembers << endl;
        
        cout << "Total Sessions Attended: " << totalSessions << endl;
    }
};

int Member::totalMembers = 0;
int Member::totalSessions = 0;

int main(){
    Member m[3] ={
        Member(201, "Sara Ali", 5),
        Member(202, "Omar Shah", 3),
        Member(203, "Aisha Khan", 4)
    };

    cout << "Member Details:" << endl;

   for (int i = 0; i < 3; i++)
   {
    m[i].displayDetails();
   };
   
   Member::displayStats();

    return 0;
}
