#include<iostream>
#include<typeinfo>
using namespace std;

class InvalidExceptionClass//user defined exception class
{
    private:
    string message;
    public:
    InvalidExceptionClass(string message)
    {
        this->message=message;
    }
    void getException(void)
    {
        cout<<"Exception:"<<message<<endl;
    }
};

class Service//Base class
{
    private://data members
    string customerName;
    string vehicleNo;
    string mobileNo;
    int totalBill;
    public:
    //Non parameterised construxctor
    //deligation list
    Service(void):customerName(""),vehicleNo(""),mobileNo(""),totalBill(0)
    {}
    //parameterised construxctor
    //deligation list
    Service(string customerName,string vehicleNo,string mobileNo):customerName(customerName),vehicleNo(vehicleNo),mobileNo(mobileNo),totalBill(0)
    {}
    //all getter setter
    void setCustomerName(string customerName)
    {
        this->customerName=customerName;
    }
    void setVehicleNo(string vehicleNo)
    {
        this->vehicleNo=vehicleNo;
    }
    void setMobileNo(int mobileNo)
    {
        this->mobileNo=mobileNo;
    }
    void setTotalBill(int totalBill)
    {
        this->totalBill=totalBill;
    }

    string getCustomerName(void)
    {
        return this->customerName;
    }
    string getVehicleNo(void)
    {
        return this->vehicleNo;
    }
    string getMobileNo(void)
    {
        return this->mobileNo;
    }
    int getTotalBill(void)
    {
        return this->totalBill;
    }

    //virtual function for accept data
    virtual void acceptData()
    {
        cout<<"Enter a customer name:";
        cin>>customerName;
        cout<<"Enter a vehicle number:";
        cin>>vehicleNo;
        cout<<"Enter a Mobile no:";
        cin>>mobileNo;
    }

    //pure virtual function 
    virtual int clacualteToatalBill(void)=0;

    //Bill display
    virtual void display(void)=0;
};


class Maitainance:public Service//inheritance from Service
{
    private://private data members
    string partName;
    int partPrice;
    int labourCharge;

    public://public members function
    //Non parameterised construxctor
    //deligation list
    Maitainance(void):partName(""),partPrice(0),labourCharge(200),Service()
    {}
    //parameterised construxctor
    //deligation list
    Maitainance(string customerName,string vehicleNo,string mobileNo,int totalBill,string partName,int partPrice,int labourCharge):partName(partName),partPrice(partPrice),labourCharge(200),Service(customerName,vehicleNo,mobileNo)
    {}

    //accept data function calling base class method
    void acceptData(void)
    {
        Service::acceptData();
        acceptData1();
    }

    //accept data local
    void acceptData1(void)
    {
        cout<<"Enter a name of part:";
        cin>>partName;
        try
        {
             cout<<"Enter a price:";
            cin>>partPrice;
            //cout<<"labour charge are fixed:200:"<<endl;
            
            if(partPrice<=0 or labourCharge<=0)
            {
                throw InvalidExceptionClass("Part price or Labour charges cant be 0");
            }
        }
        catch(InvalidExceptionClass x)
            {
                x.getException();
            }
       
    }

    //bill calculation.
    //adding tax and charges
    int clacualteToatalBill(void)
    {
       int bill=Service::getTotalBill();
       bill+=(partPrice*0.05)+partPrice;
       bill+=(labourCharge*0.05)+labourCharge;
       //cout<<"Total bill:"<< bill<<endl;
       return bill;
    }

    void display(void)
    {
        cout<<"_____________________BILL_________________________"<<endl;
        cout<<"Service type:Maintainance"<<endl; //we can also use  cout<<"Service type:"<<typeid(*ptr).name()<<endl;
        cout<<"customer name:"<<getCustomerName()<<endl;
        cout<<"Vehicle name:"<<getVehicleNo()<<endl;
        cout<<"Mobile number:"<<getMobileNo()<<endl;
        cout<<"Part name:"<<partName<<endl;
        cout<<"Part price:"<<partPrice<<endl;
        cout<<"Leboure cost:"<<200<<endl;
        cout<<"Total bill:"<<clacualteToatalBill()<<endl;
        cout<<"__________________________________________________"<<endl;
    }
};


class OilChange:public Service
{
    private://pricate data member
    string oilName;
    int oilPrice;

    public://public members function
    //Non parameterised construxctor
    //deligation list
    OilChange(void):oilName(""),oilPrice(0),Service()
    {}
    //parameterised construxctor
    //deligation list
    OilChange(string oilName,int oilPrice):oilName(oilName),oilPrice(oilPrice),Service("","","")
    {}


    //accept data function calling base class method
    void acceptData(void)
    {
        Service::acceptData();
        acceptData1();
    }

    //local data accept
    void acceptData1(void)
    {
        cout<<"Enter a name of oil:";
        cin>>oilName;
         cout<<"Enter a price:";
            cin>>oilPrice;
        try
        {
            if(oilPrice<=0)
            {
                throw InvalidExceptionClass("PRICE CANT BE 0!!!");
            }
        }
        catch(InvalidExceptionClass x)
        {
            x.getException();
        }
    }

    //bill calculation.
    //adding tax and charges
    int clacualteToatalBill(void)
    {
       int bill=Service::getTotalBill();
       bill+=(oilPrice*0.120)+oilPrice;
       //cout<<"Total bill:"<< bill<<endl;
       return bill;
    }
    
    void display()
    {
        cout<<"_____________________BILL_________________________"<<endl;
        cout<<"Service type:Oil change"<<endl; //we can also use  cout<<"Service type:"<<typeid(*ptr).name()<<endl;
        cout<<"customer name:"<<getCustomerName()<<endl;
        cout<<"Vehicle name:"<<getVehicleNo()<<endl;
        cout<<"Mobile number:"<<getMobileNo()<<endl;
        cout<<"Oil name:"<<oilName<<endl;
        cout<<"Oil price:"<<oilPrice<<endl;
        cout<<"Total bill:"<<clacualteToatalBill()<<endl;
        cout<<"__________________________________________________"<<endl;
    }
};


int menu(void)//code for menu driven input
{
    int choice;
    cout<<"________________________________________________________"<<endl;
    cout<<"0.Exit"<<endl;
    cout<<"1.Maintainance service"<<endl;
    cout<<"2.Oil change service"<<endl;
    cout<<"Enter a choice:";
    cin>>choice;
    cout<<endl;
    return choice;//return to while loop
}


int main()
{
    Service *ptr;
    int choice;
    while((choice=menu())!=0)//from nenu() function to variable choice
    {
        switch(choice)
        {
            case 1://for maintainance
            {
                ptr=new Maitainance();
                ptr->acceptData();
                //cout<<"Service type:"<<typeid(*ptr).name()<<endl;
                ptr->display();
                break;
            }
            case 2://for oil chnage
            {
                ptr=new OilChange();
                ptr->acceptData();
                //cout<<"Service type:"<<typeid(*ptr).name()<<endl;
                ptr->display();
                break;
            }
            default://any other input is invalid
            {
                cout<<"Invalid choice!"<<endl;
                break;
            }
        }
        cout<<"________________________________________________________"<<endl;
    }

    return 0;
}