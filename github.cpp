#include <iostream>
#include <string>
using namespace std;

// ------------------ Person & Tenant ------------------
class Person {
protected:
    string name;
    string email;
    string phone;
public:
    Person(): name("Unknown"), email("N/A"), phone("N/A") {}
    Person(string n, string e, string p): name(n), email(e), phone(p) {}
    void show() {
        cout << "Name: " << name << " | Email: " << email << " | Phone: " << phone << "\n";
    }
};

class Tenant : public Person {
    int tenantID;
    double deposit;
    static int idCounter;
public:
    Tenant(): Person(), tenantID(++idCounter), deposit(0) {}
    Tenant(string n,string e,string p,double d=0): Person(n,e,p), tenantID(++idCounter), deposit(d) {}

    void showTenant() {
        cout << "Tenant ID: " << tenantID << " | ";
        show();
        cout << "Deposit: " << deposit << "\n";
    }

    friend void showDeposit(Tenant t);
};
int Tenant::idCounter=0;

void showDeposit(Tenant t){
    cout << "[Friend] Deposit of Tenant " << t.name << " is " << t.deposit << "\n";
}

// ------------------ Contract -> LeaseAgreement -> ExtendedLease (Multi-level inheritance) ------------------
class Contract {
protected:
    int duration;
public:
    Contract(int d=12): duration(d) {}
    void showContract(){ cout << "Contract duration: " << duration << " months\n"; }
};

class LeaseAgreement : public Contract {
protected:
    double rent;
public:
    LeaseAgreement(int d=12,double r=5000): Contract(d), rent(r) {}
    void showLease(){ cout << "Lease duration: " << duration << " months | Rent: " << rent << "\n"; }
    LeaseAgreement operator+(LeaseAgreement l){ return LeaseAgreement(duration+l.duration,(rent+l.rent)/2); }
    LeaseAgreement& operator++(){ duration++; return *this; }
};

class ExtendedLease : public LeaseAgreement {
    int startYear;
public:
    ExtendedLease(int sy=2025,int d=12,double r=5000): LeaseAgreement(d,r), startYear(sy) {}
    void showExtended(){ cout << "Extended Lease start year: " << startYear << " | Duration: " << duration << " months | Rent: " << rent << "\n"; }
    bool operator!(){ return duration<=0; }
};

// ------------------ Payment ------------------
class Payment{
    double amount;
    string method;
    static int count;
public:
    Payment(double a=0,string m="Cash"): amount(a), method(m){ count++; }
    void show(){ cout << "Payment: " << amount << " | Method: " << method << "\n"; }
    static void showCount(){ cout << "Total payments: " << count << "\n"; }
    Payment operator+(Payment p){ return Payment(amount+p.amount,"Combined"); }
};
int Payment::count=0;

// ------------------ TenantLease (Multiple inheritance) ------------------
class TenantLease: public Tenant, public ExtendedLease {
    string address;
    Payment payments[5];
    int payCount;
public:
    TenantLease(): Tenant(), ExtendedLease(), address("Unknown"), payCount(0) {}
    TenantLease(string n,string e,string p,double d,string a,int sy,int du,double r)
        : Tenant(n,e,p,d), ExtendedLease(sy,du,r), address(a), payCount(0) {}

    void input(){
        string n,e,p,a; double d,r; int sy,du;
        cout<<"Name: "; getline(cin,n);
        cout<<"Email: "; getline(cin,e);
        cout<<"Phone: "; getline(cin,p);
        cout<<"Deposit: "; cin>>d; cin.ignore();
        cout<<"Address: "; getline(cin,a);
        cout<<"Start Year: "; cin>>sy;
        cout<<"Duration: "; cin>>du;
        cout<<"Rent: "; cin>>r; cin.ignore();
        *this=TenantLease(n,e,p,d,a,sy,du,r);
    }

    void display(){
        showTenant();
        cout<<"Address: "<<address<<"\n";
        showExtended();
        for(int i=0;i<payCount;i++) payments[i].show();
    }

    // Function overloading (3 versions)
    void makePayment(double amt){ if(payCount<5) payments[payCount++]=Payment(amt); }
    void makePayment(double amt,string m){ if(payCount<5) payments[payCount++]=Payment(amt,m); }
    void makePayment(Payment p){ if(payCount<5) payments[payCount++]=p; }

    void showFriendDeposit(){ showDeposit(*this); }
    void extendLease(){ ++(*this); }
    LeaseAgreement combineLease(ExtendedLease other){ return (*this)+other; }
};

// ------------------ Main ------------------
int main(){
    TenantLease rec[5]; int n=0; int ch;
    do{
        cout<<"\n1.Add 2.Show 3.Pay 4.Extend Lease 5.Combine Leases 6.Show Deposit 7.Exit\nChoice: "; cin>>ch; cin.ignore();
        if(ch==1 && n<5){ rec[n].input(); n++; }
        else if(ch==2){ for(int i=0;i<n;i++) rec[i].display(); }
        else if(ch==3){ int i; double amt; string m; cout<<"Record index: "; cin>>i; cout<<"Amount: "; cin>>amt; cin.ignore(); cout<<"Method: "; getline(cin,m); if(m.empty()) rec[i].makePayment(amt); else rec[i].makePayment(amt,m);}        
        else if(ch==4){ int i; cout<<"Record index: "; cin>>i; cin.ignore(); rec[i].extendLease(); }
        else if(ch==5){ int a,b; cout<<"Enter two record indices: "; cin>>a>>b; cin.ignore(); LeaseAgreement c=rec[a].combineLease(rec[b]); c.showLease(); }
        else if(ch==6){ int i; cout<<"Record index: "; cin>>i; cin.ignore(); rec[i].showFriendDeposit(); }
    }while(ch!=7);
    return 0;
}
