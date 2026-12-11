#include<vector>
#include<list>
#include<set>
#include<map>
#include<queue>
#include<stack>
#include<string>
#include <iostream>
#include<fstream>
#include<algorithm>
#include<ctime>
#include<cstdio>
#include<stdexcept>
#include<limits>
using namespace std;
struct BloodUnit {
    int id,quantity;
    string group,component,collectionDate,expiryDate,testingStatus,location,status;
};
struct Hospital {
    int id;
    string name,contact;
};
struct BloodRequest {
    int id,hospitalId,units,allocated,urgency;
    string group,component,requestedDate,status;
};
vector<BloodUnit> blood;
vector<Hospital> hospitals;
vector<BloodRequest> requests;
list<int> transactionHistory;
set<int> usedUnitIds;
map<int, string> hospitalNames;
queue<int> waitingRequests;
stack<string> undoHistory;
int nextUnitId = 1;
int nextHospitalId = 1;
int nextRequestId = 1;
string BloodGroups[] = {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};
int compatibility[8][8] ={
    {1,0,0,0,0,0,0,0},
    {1,1,0,0,0,0,0,0},
    {1,0,1,0,0,0,0,0},
    {1,1,1,1,0,0,0,0},
    {1,0,0,0,1,0,0,0},
    {1,1,0,0,1,1,0,0},
    {1,0,1,0,1,0,1,0},
    {1,1,1,1,1,1,1,1}
};
void addUnit();
void addHospital();
void addRequest();
void showUnits();
void showHospitals();
void showRequests();
void allocateBlood();
void searchUnit();
void updateUnit();
void cancelRequest();
void stockReport();
void saveData();
void loadData();
void saveBinary();
void loadBinary();
int findUnit(int id);
int findHospital(int id);
int findRequest(int id);
bool isCompatible(string recipient, string donor);
bool isExpired(string date);
bool isValidDate(string date);
void clearInput();
void showMenu();
inline int remainingUnits(int total, int allocated)
{
    return total - allocated;
}
int calculateTotal(int units)
{
    return units * 100;
}
int calculateTotal(int units, int price)
{
    return units * price;
}
template <class T>
void showMessage(T message)
{
    cout << message << endl;
}
// Template specialization
template <>
void showMessage<string>(string message)
{
    cout << "MESSAGE: " << message << endl;
}
template <class T>
class Record
{
public:
    T value;

    Record(T v)
    {
        value = v;
    }

    void display()
    {
        cout << value << endl;
    }
};
class Report
{
public:

    virtual void generate() = 0;
    virtual ~Report()
    {
     }
};
class StockReport : public Report
{
public:

    void generate() override
    {
        cout << "\n----- STOCK REPORT -----\n";

        for (int i = 0; i < (int)blood.size(); i++)
        {
            cout << blood[i].id << " "
                 << blood[i].group << " "
                 << blood[i].component << " "
                 << blood[i].quantity << " "
                 << blood[i].status << endl;
        }
    }
};
class BloodBank
{
private:
    string bankName;
public:
    static int totalOperations;
    // Default constructor
     BloodBank()
    {
        bankName = "Simple Blood Bank";
    }

    // Parameterized constructor
    BloodBank(string name) : bankName(name)
    {
     }
       // Copy constructor
   BloodBank(const BloodBank &b)
    {
        bankName = b.bankName;
    }
    // Destructor
    ~BloodBank()
    {
    }
    void display()
    {
        cout << "Blood Bank: " << bankName << endl;
    }
    void operation()
    {
        totalOperations++;
    }
    static void showOperations()
    {
        cout << "Total operations: " << totalOperations << endl;
    }
    void changeName(string name)
    {
        this->bankName = name;
    } 
       friend void showBankName(BloodBank b);
};
int BloodBank::totalOperations = 0;

void showBankName(BloodBank b)
{
    cout << "Bank name: " << b.bankName << endl;
}
class Quantity
{
public:
    int value;
    Quantity(int v = 0)
    {
        value = v;
    }
    Quantity operator+(Quantity q)
    {
        return Quantity(value + q.value);
    }
    bool operator<(Quantity q)
    {
        return value < q.value;
    }
};
bool availableFilter(BloodUnit u)
{
  return u.status == "Available";
}
void filterUnits(bool (*filter)(BloodUnit))
{
    cout << "\nAvailable units:\n";
    for (int i=0;i<(int)blood.size(); i++)
    {
        if (filter(blood[i]))        {
           cout<<blood[i].id<< " "<<blood[i].group<< " "<<blood[i].component<<endl;
        }
    }
}
int countAvailable(int index)
{
    if (index>=(int)blood.size())
        return 0;
    int current = 0;
    if (blood[index].status == "Available")
        current = 1;
    return current + countAvailable(index + 1);
}
bool isValidDate(string date)
{
    if (date.length() != 10)
        return false;
    if (date[4]!='-'||date[7]!='-')
        return false;
    for (int i=0;i<10;i++)
    {
        if(i==4||i==7)
            continue;
        if(date[i]<'0'||date[i]>'9')
            return false;
    }
    int year=stoi(date.substr(0, 4));
    int month=stoi(date.substr(5, 2));
    int day=stoi(date.substr(8, 2));
    if(year<2000||month<1||month>12)
        return false;
    int days[]={31,28,31,30,31,30,31,31,30,31,30,31};
    if (year % 400==0 || (year % 4==0 && year % 100 != 0))
        days[1]=29;
    return day>=1 && day<=days[month - 1];
}
bool isExpired(string date)
{
    time_t now=time(0);
    tm *current=localtime(&now);
    char today[11];
    sprintf(today, "%04d-%02d-%02d",
            current->tm_year + 1900,
            current->tm_mon + 1,
            current->tm_mday);
    return date < string(today);
}
int findUnit(int id)
{
    for (int i=0;i<(int)blood.size(); i++)
    {
        if (blood[i].id==id)
            return i;
    }
    return -1;
}
int findHospital(int id)
{
    for (int i=0;i<(int)hospitals.size(); i++)
    {
        if (hospitals[i].id==id)
            return i;
    }
    return -1;
}
int findRequest(int id)
{
    for (int i=0; i<(int)requests.size(); i++)
    {
        if (requests[i].id == id)
            return i;
    }
    return -1;
}
bool isCompatible(string recipient, string donor)
{
    int r=-1;
    int d=-1;
    for (int i=0;i<8;i++)
    {
        if(BloodGroups[i]==recipient)
            r=i;
        if(BloodGroups[i]==donor)
            d=i;
    }
    if (r==-1 || d==-1)
        return false;
    return compatibility[r][d]==1;
}

void addUnit()
{
    BloodUnit u;
    cout<<"\nEnter unit ID: ";
    cin>>u.id;
    if (findUnit(u.id) != -1)
        throw runtime_error("Duplicate unit ID!");
    cout<<"Blood group: ";
    cin>>u.group;
    cout<<"Component: ";
    cin>>u.component;
    cout<<"Collection date (YYYY-MM-DD): ";
    cin>>u.collectionDate;
    cout<<"Expiry date (YYYY-MM-DD): ";
    cin>>u.expiryDate;
    if (!isValidDate(u.collectionDate) ||
        !isValidDate(u.expiryDate))
        throw runtime_error("Invalid date!");
    if (u.expiryDate < u.collectionDate)
        throw runtime_error("Expiry date cannot be earlier!");
    cout<<"Quantity: ";
    cin>>u.quantity;
    if (u.quantity<=0)
        throw runtime_error("Quantity must be positive!");
    cout<<"Testing status (Tested/Untested): ";
    cin>>u.testingStatus;
    cout<<"Storage location: ";
    cin>>u.location;
    if (u.group != "O-" && u.group != "O+" && u.group != "A-" && u.group != "A+" && u.group != "B-" && u.group != "B+" && u.group != "AB-" && u.group != "AB+")
        throw runtime_error("Invalid blood group!");
    if (u.component != "WholeBlood"&&u.component != "RedCells" &&u.component != "Plasma" &&u.component != "Platelets")
        throw runtime_error("Invalid component!");
    if (u.testingStatus != "Tested" &&
        u.testingStatus != "Untested")
        throw runtime_error("Invalid testing status!");
    u.status = "Available";
    blood.push_back(u);
    usedUnitIds.insert(u.id);
    transactionHistory.push_back(u.id);
    undoHistory.push("Unit registered");
    BloodBank::totalOperations++;
    cout << "Blood unit registered successfully!\n";
        }
void addHospital()
{
    Hospital h;
    cout << "\nEnter hospital ID: ";
    cin >> h.id;
    if (findHospital(h.id) != -1)
        throw runtime_error("Duplicate hospital ID!");
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Hospital name: ";
    getline(cin, h.name);
    if (h.name.empty())
        throw runtime_error("Hospital name cannot be empty!");
    cout << "Contact: ";
    getline(cin, h.contact);
    if (h.contact.empty())
        throw runtime_error("Contact cannot be empty!");
    hospitals.push_back(h);
    hospitalNames[h.id] = h.name;
    transactionHistory.push_back(h.id);
    cout << "Hospital registered successfully!\n";
}
void addRequest()
{
    BloodRequest r;
    cout<<"\nEnter request ID: ";
    cin>>r.id;
    if (findRequest(r.id) != -1)
        throw runtime_error("Duplicate request ID!");
    cout<<"Hospital ID: ";
    cin>>r.hospitalId;
    if(findHospital(r.hospitalId)==-1)
        throw runtime_error("Hospital not found!");
    cout<<"Required blood group: ";
    cin>>r.group;
    cout<<"Component: ";
    cin>>r.component;
    bool validGroup = false;
for (int i = 0; i < 8; i++)
{
    if (r.group == BloodGroups[i])
    {
        validGroup = true;
        break;
    }
}
if (!validGroup)
    throw runtime_error("Invalid blood group!");
if (r.component != "WholeBlood" &&
    r.component != "RedCells" &&
    r.component != "Plasma" &&
    r.component != "Platelets")
{
    throw runtime_error("Invalid component!");
}
    cout<<"Number of units: ";
    cin>>r.units;
    if (r.units<=0)
        throw runtime_error("Invalid number of units!");
    cout<<"Urgency (1 = Normal, 2 = Urgent): ";
    cin>>r.urgency;
    if (r.urgency!=1 && r.urgency!=2)
        throw runtime_error("Invalid urgency!");
    cout<<"Requested date (YYYY-MM-DD): ";
    cin>>r.requestedDate;
    if(!isValidDate(r.requestedDate))
        throw runtime_error("Invalid date!");
    r.allocated=0;
    r.status="Submitted";
    requests.push_back(r);
    waitingRequests.push(r.id);
    transactionHistory.push_back(r.id);
    cout<<"Request created successfully!\n";
}
void showUnits()
{
    if(blood.empty())
    {
        cout<<"No blood units found.\n";
        return;
    }
    cout<<"\nID  GROUP  COMPONENT  QUANTITY  STATUS\n";
    for(int i = 0; i < (int)blood.size(); i++)
    {
        cout<<blood[i].id<< " "<<blood[i].group<< " "<<blood[i].component<<" " <<blood[i].quantity<< " "<<blood[i].status<<endl;
    }
}
void showHospitals()
{
    for(int i=0;i<(int)hospitals.size(); i++)
    {
        cout<<hospitals[i].id<< " "<<hospitals[i].name<< " "<<hospitals[i].contact<<endl;
    }
}
void showRequests()
{
    for (int i=0;i<(int)requests.size(); i++)
    {
        cout<<requests[i].id<< " "<<requests[i].hospitalId<< " "<<requests[i].group<< " "<<requests[i].component<< " "<<requests[i].units<< " "<< requests[i].allocated<< " "<<requests[i].status<<endl;
    }
}
void allocateBlood()
{
    int requestId;
    cout<<"Enter request ID: ";
    cin>>requestId;
    int r=findRequest(requestId);
    if (r==-1)
        throw runtime_error("Request not found!");
    if (requests[r].status=="Cancelled" ||
        requests[r].status=="Fulfilled")
        throw runtime_error("Request cannot be allocated!");
    int required=remainingUnits(
        requests[r].units,
        requests[r].allocated
    );
    if (required<=0)
        throw runtime_error("Request already fulfilled!");
    int available=0;
    for (int i=0;i<(int)blood.size();i++)
    {
        if (blood[i].group==requests[r].group &&blood[i].component==requests[r].component &&blood[i].testingStatus=="Tested" &&blood[i].status=="Available" &&!isExpired(blood[i].expiryDate) &&isCompatible(requests[r].group, blood[i].group))
        {
            available += blood[i].quantity;
        }
    }
    if (available < required)
        throw runtime_error("Not enough available blood!");
    for (int i = 0; i < (int)blood.size() && required > 0; i++)
    {
        if (blood[i].group==requests[r].group && blood[i].component==requests[r].component && blood[i].testingStatus=="Tested" &&blood[i].status=="Available" &&!isExpired(blood[i].expiryDate))
        {
            int amount=min(required, blood[i].quantity);
            blood[i].quantity-=amount;
            required-=amount;
            requests[r].allocated+=amount;
            if (blood[i].quantity==0)
                blood[i].status="Issued";
            transactionHistory.push_back(blood[i].id);
        }
    }
    if (requests[r].allocated==requests[r].units)
        requests[r].status="Fulfilled";
    else
        requests[r].status="Partially Allocated";
    cout<<"Allocation completed!\n";
    cout<< "Allocated: " <<requests[r].allocated<<endl;
    cout<<"Total amount: " <<calculateTotal(requests[r].allocated, 100)<<endl;
}
void searchUnit()
{
    int id;
    cout<<"Enter unit ID: ";
    cin>>id;
    int index=findUnit(id);
    if (index==-1)
    {
        cout<< "Unit not found!\n";
        return;
    }
    BloodUnit *ptr=&blood[index];
    cout<< "ID: "<<ptr->id<<endl;
    cout<< "Group: "<<ptr->group<<endl;
    cout<< "Component: "<<ptr->component<<endl;
    cout<< "Quantity: "<<ptr->quantity<<endl;
    cout<< "Status: "<<ptr->status<<endl;
}
void updateUnit()
{
    int id;
    cout<<"Enter unit ID: ";
    cin>>id;
    int index=findUnit(id);
    if (index==-1)
        throw runtime_error("Unit not found!");
    cout<<"Enter new quantity: ";
  if (!(cin >> blood[index].quantity))
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    throw runtime_error("Invalid quantity! Enter numbers only.");
}
if (blood[index].quantity < 0)
    throw runtime_error("Invalid quantity!");
    cout<<"Unit updated successfully!\n";
}
void cancelRequest()
{
    int id;
    cout<<"Enter request ID: ";
    cin>>id;
    int index=findRequest(id);
    if (index==-1)
        throw runtime_error("Request not found!");
    if (requests[index].status == "Cancelled")
    throw runtime_error("Request already cancelled!");
    if (requests[index].status=="Fulfilled")
        throw runtime_error("Completed request cannot be cancelled!");
    if (requests[index].allocated > 0)
    throw runtime_error("Allocated request cannot be cancelled!");
    requests[index].status="Cancelled";
    cout<<"Request cancelled successfully!\n";
}
void stockReport()
{
    StockReport report;
    Report *ptr=&report;
    ptr->generate();
    cout<<"\nAvailable unit count: "<<countAvailable(0)<<endl;
    filterUnits(availableFilter);
}
void saveData()
{
    ofstream file("blood_data.txt");
    if (!file)
        throw runtime_error("Cannot open text file!");
    file<<blood.size()<<endl;
    for (int i=0; i<(int)blood.size(); i++)
    {
        file<<blood[i].id<<endl;
        file<<blood[i].group<<endl;
        file<<blood[i].component<<endl;
        file<<blood[i].collectionDate<<endl;
        file<<blood[i].expiryDate<<endl;
        file<<blood[i].quantity<<endl;
        file<<blood[i].testingStatus<<endl;
        file<<blood[i].location<<endl;
        file<<blood[i].status<<endl;
    }
    file<<hospitals.size()<<endl;
    for (int i=0;i<(int)hospitals.size(); i++)
    {
        file<<hospitals[i].id<<endl;
        file<<hospitals[i].name<<endl;
        file<<hospitals[i].contact<<endl;
    }
    file<<requests.size()<<endl;
    for (int i = 0; i < (int)requests.size(); i++)
    {
        file<<requests[i].id << endl;
        file<<requests[i].hospitalId << endl;
        file<<requests[i].group << endl;
        file<<requests[i].component << endl;
        file<<requests[i].units << endl;
        file<<requests[i].allocated << endl;
        file<<requests[i].urgency << endl;
        file<<requests[i].requestedDate << endl;
        file<<requests[i].status << endl;
    }
    file.close();
    cout<<"Text data saved successfully!\n";
}
void loadData()
{
    ifstream file("blood_data.txt");
    if (!file)
        throw runtime_error("Data file not found!");
    blood.clear();
    hospitals.clear();
    requests.clear();
    usedUnitIds.clear();
    hospitalNames.clear();
    nextUnitId = 1;
    nextHospitalId = 1;
    nextRequestId = 1;
    int count;
    if (!(file >> count) || count < 0 || count > 100000)
        throw runtime_error("Invalid blood unit count!");
    for (int i = 0; i < count; i++)
    {
        BloodUnit u;
        if (!(file >> u.id >> u.group >> u.component >> u.collectionDate >> u.expiryDate >> u.quantity >> u.testingStatus>> u.location >> u.status))
            throw runtime_error("Invalid blood unit data!");
        blood.push_back(u);
        usedUnitIds.insert(u.id);
        if (u.id >= nextUnitId)
            nextUnitId = u.id + 1;
    }
    if (!(file >> count) || count < 0 || count > 100000)
        throw runtime_error("Invalid hospital count!");
    for (int i = 0; i < count; i++)
    {
        Hospital h;
        if (!(file >> h.id))
            throw runtime_error("Invalid hospital ID!");
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        if (!getline(file, h.name) || !getline(file, h.contact))
            throw runtime_error("Invalid hospital data!");
        hospitals.push_back(h);
        hospitalNames[h.id] = h.name;
        if (h.id >= nextHospitalId)
            nextHospitalId = h.id + 1;
    }
    if (!(file >> count) || count < 0 || count > 100000)
        throw runtime_error("Invalid request count!");
    for (int i = 0; i < count; i++)
    {
        BloodRequest r;
        if (!(file >> r.id >> r.hospitalId>> r.group >> r.component>> r.units >> r.allocated  >> r.urgency >> r.requestedDate>> r.status))
            throw runtime_error("Invalid request data!");
        requests.push_back(r);
        if (r.id >= nextRequestId)
            nextRequestId = r.id + 1;
    }
    while (!waitingRequests.empty())
        waitingRequests.pop();
    for (int i = 0; i < (int)requests.size(); i++)
    {
        if (requests[i].urgency == 2 &&
            requests[i].status != "Fulfilled" &&
            requests[i].status != "Cancelled")
        {
            waitingRequests.push(requests[i].id);
        }
    }
    for (int i = 0; i < (int)requests.size(); i++)
    {
        if (requests[i].urgency == 1 &&
            requests[i].status != "Fulfilled" &&
            requests[i].status != "Cancelled")
        {
            waitingRequests.push(requests[i].id);
        }
    }
    cout << "Text data loaded successfully!\n";
}
void saveBinary()
{
    ofstream file("blood_data.bin", ios::binary);
    if (!file)
        throw runtime_error("Cannot open binary file!");
    auto writeInt = [&](int value) {
        file.write(reinterpret_cast<const char*>(&value), sizeof(value));
    };
    auto writeString=[&](const string& value) {
        size_t length=value.size();
        file.write(reinterpret_cast<const char*>(&length), sizeof(length));
        file.write(value.data(), length);
    };
    writeInt((int)blood.size());
    for (const auto& u : blood) {
        writeInt(u.id);
        writeString(u.group);
        writeString(u.component);
        writeString(u.collectionDate);
        writeString(u.expiryDate);
        writeInt(u.quantity);
        writeString(u.testingStatus);
        writeString(u.location);
        writeString(u.status);
    }
    writeInt((int)hospitals.size());
    for (const auto& h : hospitals) {
        writeInt(h.id);
        writeString(h.name);
        writeString(h.contact);
    }
    writeInt((int)requests.size());
    for (const auto& r : requests) {
        writeInt(r.id);
        writeInt(r.hospitalId);
        writeString(r.group);
        writeString(r.component);
        writeInt(r.units);
        writeInt(r.allocated);
        writeInt(r.urgency);
        writeString(r.requestedDate);
        writeString(r.status);
    }
    if (!file)
        throw runtime_error("Failed to save binary data!");
    cout<<"Binary data saved!\n";
}
void loadBinary()
{
    ifstream file("blood_data.bin", ios::binary);
    if (!file)
        throw runtime_error("Binary file not found!");
    auto readInt = [&]() {
        int value;
        if (!file.read(reinterpret_cast<char*>(&value), sizeof(value)))
            throw runtime_error("Invalid binary file!");
        return value;
    };
    auto readString = [&]() {
        size_t length;
        if (!file.read(reinterpret_cast<char*>(&length), sizeof(length)) ||
            length>1000000)
            throw runtime_error("Invalid binary file!");
        string value(length, '\0');
        if (length>0 && !file.read(&value[0], length))
            throw runtime_error("Invalid binary file!");
        return value;
    };
    blood.clear();
    hospitals.clear();
    requests.clear();
    usedUnitIds.clear();
    hospitalNames.clear();
    int count=readInt();
    if (count<0 || count>100000)
        throw runtime_error("Invalid blood unit count!");
    for (int i=0;i<count;++i) {
        BloodUnit u;
        u.id=readInt();
        u.group=readString();
        u.component=readString();
        u.collectionDate=readString();
        u.expiryDate=readString();
        u.quantity=readInt();
        u.testingStatus=readString();
        u.location=readString();
        u.status=readString();
        blood.push_back(u);
        usedUnitIds.insert(u.id);
if (u.id >= nextUnitId)
    nextUnitId = u.id + 1;
    }
    count=readInt();
    if (count<0 || count>100000)
        throw runtime_error("Invalid hospital count!");
    for (int i=0;i<count;++i) {
        Hospital h;
        h.id=readInt();
        h.name=readString();
        h.contact=readString();
        hospitals.push_back(h);
        hospitalNames[h.id] = h.name;
        if (h.id >= nextHospitalId)
    nextHospitalId = h.id + 1;
    }
    count=readInt();
    if (count<0 || count>100000)
        throw runtime_error("Invalid request count!");
    for (int i=0;i<count; ++i) {
        BloodRequest r;
        r.id = readInt();
        r.hospitalId = readInt();
        r.group = readString();
        r.component = readString();
        r.units = readInt();
        r.allocated = readInt();
        r.urgency = readInt();
        r.requestedDate = readString();
        r.status = readString();
        requests.push_back(r);
        if (r.id >= nextRequestId)
    nextRequestId = r.id + 1;
    }
    while (!waitingRequests.empty())
    waitingRequests.pop();
for (int i = 0; i < (int)requests.size(); i++)
{
    if (requests[i].urgency == 2 &&
        requests[i].status != "Fulfilled" &&
        requests[i].status != "Cancelled")
    {
        waitingRequests.push(requests[i].id);
    }
}
for (int i = 0; i < (int)requests.size(); i++)
{
    if (requests[i].urgency == 1 &&
        requests[i].status != "Fulfilled" &&
        requests[i].status != "Cancelled")
    {
        waitingRequests.push(requests[i].id);
    }
}
    while (!waitingRequests.empty())
    waitingRequests.pop();
for (int i = 0; i < (int)requests.size(); i++)
{
    if (requests[i].urgency == 2 &&
        requests[i].status != "Fulfilled" &&
        requests[i].status != "Cancelled")
    {
        waitingRequests.push(requests[i].id);
    }
}
for (int i = 0; i < (int)requests.size(); i++)
{
    if (requests[i].urgency == 1 &&
        requests[i].status != "Fulfilled" &&
        requests[i].status != "Cancelled")
    {
        waitingRequests.push(requests[i].id);
    }
}
    cout<<"Binary data loaded!\n";
    
}

void showMenu()
{
    cout << "\n===== BLOOD BANK MENU =====\n"<< "1 - Add blood unit\n"<< "2 - Add hospital\n" << "3 - Create blood request\n"  << "4 - Show blood units\n"<< "5 - Show hospitals\n"<< "6 - Show requests\n"<< "7 - Allocate blood\n"<< "8 - Search blood unit\n"<< "9 - Update blood unit\n"<< "10 - Cancel request\n"<< "11 - View stock report\n"<< "12 - Save data\n"<< "13 - Save binary data\n"<< "14 - Load binary data\n"<< "0 - Exit\n";
}
int main()
{
    BloodBank bank;
    int choice=-1;
    cout<<" BLOOD BANK INVENTORY MANAGEMENT\n";
    bank.display();
    try
    {
        loadData();
    }
    catch(exception &e)
    {
        cout<<"Loading: "<<e.what()<<endl;
    }
    do
    {
        showMenu();
        cout<<"\nEnter your choice: ";
        if (!(cin >> choice))
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid input! Enter numbers only.\n";
    continue;
}
        try
        {
            switch (choice)
            {
                case 1: addUnit(); break;
                case 2: addHospital(); break;
                case 3: addRequest(); break;
                case 4: showUnits(); break;
                case 5: showHospitals(); break;
                case 6: showRequests(); break;
                case 7: allocateBlood(); break;
                case 8: searchUnit(); break;
                case 9: updateUnit(); break;
                case 10: cancelRequest(); break;
                case 11: stockReport(); break;
                case 12: saveData(); break;
                case 13: saveBinary(); break;
                case 14: loadBinary(); break;
                case 0:
                    saveData();
                    cout<<"\nThank you for using Blood Bank System!\n";
                    break;
                default:
                    cout<<"Invalid choice! Try again.\n";
            }
        }
        catch (exception &e)
        {
            cout<<"\nError: "<<e.what()<<endl;
        }
    } while (choice!=0);
    return 0;
}