#include <iostream>
#include <cstdlib>
#include <ctime>
#include <unistd.h>

using namespace std;

class Spacecraft
{
protected:
    int fuel;
    int speed;
    int stability;

public:
    Spacecraft()
    {
        fuel = 0;
        speed = 0;
        stability = 100;
    }

    virtual void showStatus()
    {
        cout << "Basic Spacecraft\n";
    }
};

class Rocket : public Spacecraft
{
private:
    int distance, target;
    int actionCount, safePhase;
    int difficulty;

    int eventsSurvived;
    int turnsSinceLeak;
    int turnsSinceEvent;

    int baseEventRate;
    int damageMultiplier;

    bool engineFire, fuelLeak, navigationError, engineOverheat;

    string log[200];
    int logCount;

    string missionName;
    string phase;
    string failureReason;

public:
    Rocket()
    {
        distance = 0;
        speed = 0;
        stability = 100;

        engineFire = fuelLeak = navigationError = engineOverheat = false;

        eventsSurvived = 0;
        turnsSinceLeak = 0;
        turnsSinceEvent = 0;
        logCount = 0;
    }

    void addLog(string s)
    {
        if(logCount < 200)
            log[logCount++] = s;
    }

    void chooseDifficulty()
    {
        cout << "\nChoose Difficulty\n1 Easy\n2 Normal\n3 Hard\n";
        cin >> difficulty;

        if(difficulty == 1)
        {
            fuel = 5000;
            baseEventRate = 15;
            damageMultiplier = 1;
        }
        else if(difficulty == 2)
        {
            fuel = 3000;
            baseEventRate = 25;
            damageMultiplier = 2;
        }
        else
        {
            fuel = 2000;
            baseEventRate = 35;
            damageMultiplier = 3;
        }
    }

    void assignMission()
    {
        if(difficulty == 1)
        {
            missionName = "Earth Orbit Mission";
            target = 500;
        }
        else if(difficulty == 2)
        {
            missionName = "Moon Mission";
            target = 5000;
        }
        else
        {
            missionName = "Mars Mission";
            target = 10000;
        }

        actionCount = 0;
        safePhase = rand()%3 + 2;

        cout << "\nMission Assigned: " << missionName << endl;
        cout << "Target Distance: " << target << endl;
        cout << "Fuel: " << fuel << endl;
    }

    void missionBriefing()
    {
        cout << "\n---------------------------------\n";
        cout << "        MISSION BRIEFING\n";
        cout << "---------------------------------\n";

        cout << "Mission: " << missionName << endl;

        if(missionName == "Earth Orbit Mission")
        {
            cout << "Objective: Achieve stable orbit around Earth.\n";
        }
        else if(missionName == "Moon Mission")
        {
            cout << "Objective: Reach Moon orbit safely.\n";
        }
        else
        {
            cout << "Objective: Reach Mars successfully.\n";
        }

        cout << "---------------------------------\n";
    }

    void updatePhase()
    {
        if(distance < target*0.3) phase = "Launch";
        else if(distance < target*0.7) phase = "Transit";
        else phase = "Landing";
    }

    void showStatus()
    {
        updatePhase();

        cout << "\n--- STATUS ---\n";
        cout << "Phase: " << phase << endl;
        cout << "Fuel: " << fuel << endl;
        cout << "Distance: " << distance << "/" << target << endl;
        cout << "Speed: " << speed << endl;
        cout << "Stability: " << stability << endl;

        if(engineFire) cout << "⚠ ENGINE FIRE\n";
        if(fuelLeak) cout << "⚠ FUEL LEAK\n";
        if(engineOverheat) cout << "⚠ ENGINE OVERHEATING\n";
        if(navigationError) cout << "⚠ NAVIGATION ERROR\n";
    }

    void increaseThrust()
    {
        actionCount++;
        turnsSinceEvent++;

        cout << "\n[Command] Increasing thrust...\n";

        fuel -= 100;
        distance += 200;
        speed += 200;
        stability -= 5;

        addLog("Thrust");
        eventChance(baseEventRate);
    }

    void reduceThrust()
    {
        actionCount++;
        turnsSinceEvent++;

        cout << "\n[Command] Reducing thrust...\n";

        speed -= 100;
        if(speed < 0) speed = 0;

        if(engineOverheat)
        {
            engineOverheat = false;
            cout << "Engine cooled\n";
            addLog("Overheat Fixed");
        }
    }

    void cruise()
    {
        actionCount++;
        turnsSinceEvent++;

        cout << "\n[Command] Cruising...\n";

        fuel -= 60;
        distance += 150;

        if(navigationError)
        {
            cout << "Navigation error slowing progress\n";
            distance -= 50;
        }

        addLog("Cruise");
        eventChance(baseEventRate);
    }

    void stabilize()
    {
        actionCount++;
        turnsSinceEvent++;

        cout << "\n[Command] Stabilizing...\n";

        stability += 10;
        fuel -= 20;

        addLog("Stabilize");
    }

    void fireExtinguisher()
    {
        actionCount++;
        turnsSinceEvent++;

        if(engineFire)
        {
            cout << "\n[Command] Fire suppression activated\n";
            engineFire = false;
            addLog("Fire Fixed");
        }
    }

    void sealLeak()
    {
        actionCount++;
        turnsSinceEvent++;

        if(fuelLeak)
        {
            cout << "\n[Command] Sealing leak...\n";
            fuelLeak = false;
            turnsSinceLeak = 0;
            addLog("Leak Fixed");
        }
    }

    void repairNavigation()
    {
        actionCount++;
        turnsSinceEvent++;

        if(navigationError)
        {
            cout << "\n[Command] Repairing navigation...\n";
            navigationError = false;
            addLog("Navigation Fixed");
        }
    }

    void eventChance(int p)
    {
        if(actionCount < safePhase) return;

        int dynamic = p + (turnsSinceEvent * 5);
        if(dynamic > 60) dynamic = 60;

        if(rand()%100 < dynamic)
        {
            randomEvent();
            turnsSinceEvent = 0;
        }
    }

    void randomEvent()
    {
        int e = rand()%10;

        if(e < 3)
        {
            int p = rand()%3;

            if(p==0)
            {
                cout<<"\n✔ Gravity Assist!\n";
                distance += 250;
            }
            else if(p==1)
            {
                cout<<"\n✔ Solar Boost!\n";
                distance += 150;
                fuel += 50;
            }
            else
            {
                cout<<"\n✔ Shortcut Found!\n";
                target -= 200;
            }

            addLog("Positive Event");
        }
        else
        {
            int n = rand()%5;

            if(n==0)
            {
                cout<<"\n⚠ Fuel Leak!\n";
                fuelLeak = true;
            }
            else if(n==1)
            {
                cout<<"\n⚠ ENGINE FIRE!\n";
                engineFire = true;
            }
            else if(n==2)
            {
                cout<<"\n⚠ Navigation Error!\n";
                navigationError = true;
            }
            else if(n==3)
            {
                cout<<"\n⚠ ENGINE OVERHEATING!\n";
                engineOverheat = true;
            }
            else
            {
                cout<<"\n⚠ Meteor Strike!\n";
                stability -= 20 * damageMultiplier;
            }

            addLog("Negative Event");
        }

        eventsSurvived++;
    }

    void continuousDamage()
    {
        if(fuelLeak)
        {
            fuel -= 30 * damageMultiplier;
            turnsSinceLeak++;
        }

        if(turnsSinceLeak>=3)
        {
            cout<<"\nLeak caused FIRE!\n";
            engineFire = true;
            turnsSinceLeak=0;
        }

        if(engineFire)
        {
            fuel -= 50 * damageMultiplier;
            stability -= 10 * damageMultiplier;
        }
    }

    bool success()
    {
        if(distance>=target)
        {
            cout<<"\nMISSION SUCCESS\n";
            showScore();
            return true;
        }
        return false;
    }

    bool failed()
    {
        if(fuel <= 0)
        {
            failureReason = "Fuel Exhausted";
            cout<<"\nMISSION FAILED\n";
            cout<<"Reason: "<<failureReason<<endl;
            showScore();
            return true;
        }

        if(stability <= 20)
        {
            failureReason = "Rocket Lost Stability";
            cout<<"\nMISSION FAILED\n";
            cout<<"Reason: "<<failureReason<<endl;
            showScore();
            return true;
        }

        return false;
    }

    void showScore()
    {
        int score = fuel + stability + eventsSurvived*50;

        char g;
        if(score>5000) g='S';
        else if(score>3000) g='A';
        else if(score>2000) g='B';
        else if(score>1000) g='C';
        else g='F';

        cout<<"\nScore: "<<score<<"\nGrade: "<<g<<endl;
    }
};

void boot()
{
    cout<<"SPACE MISSION CONTROL\n";
    sleep(2);
    cout<<"Initializing systems...\n";
    sleep(2);
}

void launch()
{
    cout<<"\nLaunch sequence initiated\n";
    sleep(2);

    for(int i=5;i>0;i--)
    {
        cout<<i<<"...\n";
        sleep(1);
    }

    cout<<"LIFT OFF!\n";
}

int main()
{
    srand(time(0));

    boot();

    Rocket r;

    r.chooseDifficulty();

    cout<<"\nAssigning mission...\n";
    sleep(2);

    r.assignMission();
    r.missionBriefing();

    sleep(2);
    launch();

    int ch;

    while(true)
    {
        cout<<"\n1 Status\n2 Thrust\n3 Reduce Thrust\n4 Cruise\n5 Stabilize\n6 Fire Extinguisher\n7 Seal Leak\n8 Repair Navigation\n9 Exit\n";
        cin>>ch;

        if(ch==1) r.showStatus();
        else if(ch==2) r.increaseThrust();
        else if(ch==3) r.reduceThrust();
        else if(ch==4) r.cruise();
        else if(ch==5) r.stabilize();
        else if(ch==6) r.fireExtinguisher();
        else if(ch==7) r.sealLeak();
        else if(ch==8) r.repairNavigation();
        else break;

        r.continuousDamage();

        if(r.failed() || r.success()) break;
    }

    cout<<"\nMission Ended\n";
    return 0;
}
