#include <iostream>
#include <string>
using namespace std;

class Device{
    public:
    string name;
    float power;
    float hours;

    Device(string n = "", float p = 0.0, float hrs = 0.0) : name(n), power(p), hours(hrs) {}

    string getName() { return name; }
    float getPower() { return power; }
    float getHours() { return hours; }
    float DailyEnergy() const { return (power * hours) / 1000.0; }

};

class Discount{
    private:
    float discountPercentage;

    public:

    Discount(float dP) : discountPercentage(dP){}


    float applyDiscount(float totalCost){
        float CostAfter = 0.0;

        CostAfter = (1-discountPercentage/100.0) * totalCost;

        return CostAfter;
    }
};

class EntertainmentRoom : public Discount{
    private:
    Device devices[5];
    int deviceCount;
    const float costPerKWH = 0.15;

    public:

    EntertainmentRoom(float dP) : Discount(dP), deviceCount(0){}

    void addDevice(const Device& d){
        if(deviceCount < 5){
            devices[deviceCount++] = d;
        }
        else{
            cout << "Cannot add more than 5 devices" << endl;
        }
    }

    float calculateTotalEnergy(){
        float TotalEnergy = 0.0;

        for(int i=0; i<deviceCount; i++){
            TotalEnergy += devices[i].DailyEnergy();
        }
        return TotalEnergy;
    }

    float totalCost = calculateTotalEnergy() * costPerKWH;

    Device findHighestEnergyDevice(){
        int Highest = 0;

        for(int i=1; i<deviceCount; i++){
            if(devices[i].DailyEnergy() > devices[Highest].DailyEnergy()){
                Highest = i;
            }
        }
        return devices[Highest];
    }

    void displayEnergySummary(){
        cout << "Entertainment Room Devices:" << endl;

        for(int i=0; i<deviceCount; i++){
            cout << devices[i].getName() << ": " 
                 << devices[i].getPower() << "W, " 
                 << devices[i].getHours() << " hours/day" << endl;
            }

        cout << "Total Energy Consumption: " << calculateTotalEnergy() << endl;
        cout << "Total Cost before discount: " << totalCost << endl;
        cout << "Total Cost after discount: " << applyDiscount(totalCost) << endl;

        Device HED = findHighestEnergyDevice();
        cout << "Highest Energy Consuming Device: " << HED.getName() << " (" << HED.getPower() << "W, " << HED.getHours() << " hours/day)" << endl;  
    }
};

int main(){
    EntertainmentRoom room(15.0);

    room.addDevice(Device("TV", 100, 6));
    room.addDevice(Device("Gaming Console", 200, 4));
    room.addDevice(Device("Sound System", 150, 5));

    room.displayEnergySummary();

    return 0;
}
