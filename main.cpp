# include <iostream>
# include <stdlib.h>
# include <assert.h>
# include <ctime>
using namespace std;

//constants
const int TOTAL_DUELS = 10000;
const int AARON_SHOT_RANGE = 3;
const int BOB_SHOT_RANGE = 2;
const int PERCENT = 100;

//controls output during testing and simulation
bool show_shot_messages = true;
bool Aaron_first_shot = true;

//prototypes
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);
void Aaron_shoots1(bool& B_alive, bool& C_alive);
void Bob_shoots(bool& A_alive, bool& C_alive);
void Charlie_shoots(bool& A_alive, bool& B_alive);
void Aaron_shoots2(bool& B_alive, bool& C_alive);

//test drivers
void test_at_least_two_alive(void);
void test_Aaron_shoots1(void);
void test_Bob_shoots(void);
void test_Charlie_shoots(void);
void test_Aaron_shoots2(void);



int main()
{
    //random results for each run
    srand(time(0));

    //test functions before running simulation
    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();

    //turn off shooting messages during simulations
    show_shot_messages = false;

    //stats (strategy 1)
    int Aaron1_wins = 0;
    int Bob_wins = 0;
    int Charlie_wins = 0;

    //simulation (strategy 1)
    cout << "\nReady to test strategy 1 (run 10000 times):\n";

    for (int i = 0; i < TOTAL_DUELS; i++)
    {
        bool A_alive = true;
        bool B_alive = true;
        bool C_alive = true;

        while (at_least_two_alive(A_alive, B_alive, C_alive))
        {
            //Aaron's turn
            if (A_alive)
            {
                Aaron_shoots1(B_alive, C_alive);
            }
            //Bob's turn
            if (at_least_two_alive(A_alive, B_alive, C_alive) && B_alive)
            {
                Bob_shoots(A_alive, C_alive);
            }
            //Charlie's turn
            if (at_least_two_alive(A_alive, B_alive, C_alive) && C_alive)
            {
                Charlie_shoots(A_alive, B_alive);
            }
        }

        //get stats on who won
        if (A_alive)
        {
            Aaron1_wins++;
        }
        else if (B_alive)
        {
            Bob_wins++;
        }
        else
        {
            Charlie_wins++;
        }
    }

    //print results (strategy 1)
    cout << "Aaron won " << Aaron1_wins << "/" << TOTAL_DUELS << " duels or "
         << (Aaron1_wins / (double)TOTAL_DUELS) * PERCENT << "%\n";

    cout << "Bob won " << Bob_wins << "/" << TOTAL_DUELS << " duels or "
         << (Bob_wins / (double)TOTAL_DUELS) * PERCENT << "%\n";

    cout << "Charlie won " << Charlie_wins << "/" << TOTAL_DUELS << " duels or "
         << (Charlie_wins / (double)TOTAL_DUELS) * PERCENT << "%\n";


    //stats (strategy 2)
    int Aaron2_wins = 0;
    Bob_wins = 0;
    Charlie_wins = 0;

    //simulation (strategy 2)
    cout << "\nReady to test strategy 2 (run 10000 times):\n";

    for (int i = 0; i < TOTAL_DUELS; i++)
    {
        bool A_alive = true;
        bool B_alive = true;
        bool C_alive = true;

        //reset Aaron's first shot for each duel
        Aaron_first_shot = true;

        while (at_least_two_alive(A_alive, B_alive, C_alive))
        {
            //Aaron's turn
            if (A_alive)
            {
                Aaron_shoots2(B_alive, C_alive);
            }
            //Bob's turn
            if (at_least_two_alive(A_alive, B_alive, C_alive) && B_alive)
            {
                Bob_shoots(A_alive, C_alive);
            }
            //Charlie's turn
            if (at_least_two_alive(A_alive, B_alive, C_alive) && C_alive)
            {
                Charlie_shoots(A_alive, B_alive);
            }
        }

        //get stats on who won
        if (A_alive)
        {
            Aaron2_wins++;
        }
        else if (B_alive)
        {
            Bob_wins++;
        }
        else
        {
            Charlie_wins++;
        }
    }

    //print results (strategy 2)
    cout << "Aaron won " << Aaron2_wins << "/" << TOTAL_DUELS << " duels or "
         << (Aaron2_wins / (double)TOTAL_DUELS) * PERCENT << "%\n";

    cout << "Bob won " << Bob_wins << "/" << TOTAL_DUELS << " duels or "
         << (Bob_wins / (double)TOTAL_DUELS) * PERCENT << "%\n";

    cout << "Charlie won " << Charlie_wins << "/" << TOTAL_DUELS << " duels or "
         << (Charlie_wins / (double)TOTAL_DUELS) * PERCENT << "%\n";


    //print conclusion (should always print strat 2 is better)
    if (Aaron2_wins > Aaron1_wins)
    {
        cout << "\nStrategy 2 is better than Strategy 1.\n\n";
    }
    else if (Aaron2_wins < Aaron1_wins)
    {
        cout << "\nStrategy 1 is better than Strategy 2.\n\n";
    }
    else
    {
        cout << "\nBoth strategies resulted in the same number of wins.\n\n";
    }
}



//implementations of prototypes
bool at_least_two_alive(bool a_alive, bool b_alive, bool c_alive)
{
    //at least two people must be alive
    return (a_alive + b_alive + c_alive) >= 2;
}

void Aaron_shoots1(bool& b_alive, bool& c_alive)
{
    //Aaron shoots more accurate shooter with 1/3 chance of hitting
    if (c_alive == true)
    {
        if (show_shot_messages)
            cout << "Aaron is shooting at Charlie." << endl;

        int shoot_target_result = rand() % AARON_SHOT_RANGE;

        if (shoot_target_result == 0)
        {
            c_alive = false;
            if (show_shot_messages)
                cout << "Charlie is dead." << endl;
        }
        else
        {
            if (show_shot_messages)
                cout << "Aaron misses." << endl;
        }
    }
    else if (b_alive == true)
    {
        if (show_shot_messages)
            cout << "Aaron is shooting at Bob." << endl;

        int shoot_target_result = rand() % AARON_SHOT_RANGE;

        if (shoot_target_result == 0)
        {
            b_alive = false;
            if (show_shot_messages)
                cout << "Bob is dead." << endl;
        }
        else
        {
            if (show_shot_messages)
                cout << "Aaron misses." << endl;
        }
    }
}

void Bob_shoots(bool& a_alive, bool& c_alive)
{
    //Bob shoots more accurate shooter with 1/2 chance of hitting
    if (c_alive == true)
    {
        if (show_shot_messages)
            cout << "Bob is shooting at Charlie." << endl;

        int shoot_target_result = rand() % BOB_SHOT_RANGE;

        if (shoot_target_result == 0)
        {
            c_alive = false;
            if (show_shot_messages)
                cout << "Charlie is dead." << endl;
        }
        else
        {
            if (show_shot_messages)
                cout << "Bob misses." << endl;
        }
    }
    else if (a_alive == true)
    {
        if (show_shot_messages)
            cout << "Bob is shooting at Aaron." << endl;

        int shoot_target_result = rand() % BOB_SHOT_RANGE;

        if (shoot_target_result == 0)
        {
            a_alive = false;
            if (show_shot_messages)
                cout << "Aaron is dead." << endl;
        }
        else
        {
            if (show_shot_messages)
                cout << "Bob misses." << endl;
        }
    }
}

void Charlie_shoots(bool& a_alive, bool& b_alive)
{
    //Charlie shoots more accurate shooter with 100% chance of hitting
    if (b_alive == true)
    {
        if (show_shot_messages)
            cout << "Charlie is shooting at Bob." << endl;

        b_alive = false;

        if (show_shot_messages)
            cout << "Bob is dead." << endl;
    }
    else if (a_alive == true)
    {
        if (show_shot_messages)
            cout << "Charlie is shooting at Aaron." << endl;

        a_alive = false;

        if (show_shot_messages)
            cout << "Aaron is dead." << endl;
    }
}

void Aaron_shoots2(bool& b_alive, bool& c_alive)
{
    //Strategy 2: Aaron intentionally misses his first shot
    if (Aaron_first_shot == true)
    {
        if (show_shot_messages)
        {
            cout << "Aaron intentionally misses his first shot." << endl;
            cout << "Both Bob and Charlie are alive." << endl;
        }

        Aaron_first_shot = false;
    }
    //After the first shot, Aaron shoots the most accurate shooter
    else
    {
        Aaron_shoots1(b_alive, c_alive);
    }
}



//implementations of test drivers
void test_at_least_two_alive(void)
{
    cout << "Unit Testing 1: Function - at_least_two_alive()\n";

    cout << "Case 1: Aaron alive, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(true, true, true));
    cout << "Case passed ...\n";

    cout << "Case 2: Aaron dead, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(false, true, true));
    cout << "Case passed ...\n";

    cout << "Case 3: Aaron alive, Bob dead, Charlie alive\n";
    assert(true == at_least_two_alive(true, false, true));
    cout << "Case passed ...\n";

    cout << "Case 4: Aaron alive, Bob alive, Charlie dead\n";
    assert(true == at_least_two_alive(true, true, false));
    cout << "Case passed ...\n";

    cout << "Case 5: Aaron dead, Bob dead, Charlie alive\n";
    assert(false == at_least_two_alive(false, false, true));
    cout << "Case passed ...\n";

    cout << "Case 6: Aaron dead, Bob alive, Charlie dead\n";
    assert(false == at_least_two_alive(false, true, false));
    cout << "Case passed ...\n";

    cout << "Case 7: Aaron alive, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(true, false, false));
    cout << "Case passed ...\n";

    cout << "Case 8: Aaron dead, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(false, false, false));
    cout << "Case passed ...\n";
}

void test_Aaron_shoots1(void)
{
    cout << "\nUnit Testing 2: Function - Aaron_shoots1(Bob_alive, Charlie_alive)\n";

    bool B_alive, C_alive;

    //test that Aaron shoots most accurate shooter first
    cout << "Case 1: Bob alive, Charlie alive\n";
    B_alive = true;
    C_alive = true;
    Aaron_shoots1(B_alive, C_alive);
    assert(B_alive == true);

    //test that Aaron shoots remaining shooter if other is dead
    cout << "Case 2: Bob dead, Charlie alive\n";
    B_alive = false;
    C_alive = true;
    Aaron_shoots1(B_alive, C_alive);
    assert(B_alive == false);

    //test that Aaron shoots remaining shooter if other is dead
    cout << "Case 3: Bob alive, Charlie dead\n";
    B_alive = true;
    C_alive = false;
    Aaron_shoots1(B_alive, C_alive);
    assert(C_alive == false);
}

void test_Bob_shoots(void)
{
    cout << "\nUnit Testing 3: Function - Bob_shoots(Aaron_alive, Charlie_alive)\n";

    bool A_alive, C_alive;

    //test that Bob shoots most accurate shooter first
    cout << "Case 1: Aaron alive, Charlie alive\n";
    A_alive = true;
    C_alive = true;
    Bob_shoots(A_alive, C_alive);
    assert(A_alive == true);

    //test that Bob shoots remaining shooter if other is dead
    cout << "Case 2: Aaron dead, Charlie alive\n";
    A_alive = false;
    C_alive = true;
    Bob_shoots(A_alive, C_alive);
    assert(A_alive == false);

    //test that Bob shoots remaining shooter if other is dead
    cout << "Case 3: Aaron alive, Charlie dead\n";
    A_alive = true;
    C_alive = false;
    Bob_shoots(A_alive, C_alive);
    assert(C_alive == false);
}

void test_Charlie_shoots(void)
{
    cout << "\nUnit Testing 4: Function - Charlie_shoots(Aaron_alive, Bob_alive)\n";

    bool A_alive, B_alive;

    //test that Charlie shoots most accurate shooter first
    cout << "Case 1: Aaron alive, Bob alive\n";
    A_alive = true;
    B_alive = true;
    Charlie_shoots(A_alive, B_alive);
    assert(A_alive == true);
    assert(B_alive == false);

    //test that Charlie shoots & hits remaining shooter if other is dead
    cout << "Case 2: Aaron dead, Bob alive\n";
    A_alive = false;
    B_alive = true;
    Charlie_shoots(A_alive, B_alive);
    assert(A_alive == false);
    assert(B_alive == false);

    //test that Charlie shoots & hits remaining shooter if other is dead
    cout << "Case 3: Aaron alive, Bob dead\n";
    A_alive = true;
    B_alive = false;
    Charlie_shoots(A_alive, B_alive);
    assert(B_alive == false);
    assert(A_alive == false);
}

void test_Aaron_shoots2(void)
{
    cout << "\nUnit Testing 5: Function - Aaron_shoots2(Bob_alive, Charlie_alive)\n";

    bool B_alive, C_alive;

    //test that Aaron intentionally misses his first shot
    cout << "Case 1: Bob alive, Charlie alive\n";
    B_alive = true;
    C_alive = true;
    Aaron_first_shot = true;
    Aaron_shoots2(B_alive, C_alive);
    assert(B_alive == true);
    assert(C_alive == true);

    //test that Aaron shoots Charlie if Bob is already dead
    cout << "Case 2: Bob dead, Charlie alive\n";
    B_alive = false;
    C_alive = true;
    Aaron_first_shot = false;
    Aaron_shoots2(B_alive, C_alive);
    assert(B_alive == false);

    //test that Aaron shoots Bob if Charlie is already dead
    cout << "Case 3: Bob alive, Charlie dead\n";
    B_alive = true;
    C_alive = false;
    Aaron_first_shot = false;
    Aaron_shoots2(B_alive, C_alive);
    assert(C_alive == false);
}




/*
#include <iostream>
#include <stdlib.h>
#include <assert.h>
#include <ctime>
using namespace std;

class duel{
    private:
        bool A_alive = true;
        bool B_alive = true;
        bool C_alive = true;

        int Aprob = 3;
        int Bprob = 5;

        //helps Aaron skip the first round.
        int round = 1;
        

    public:
        bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive){
            if((A_alive && B_alive) || (B_alive && C_alive) || (A_alive && C_alive)){
                return true;
            }
            else{
                return false;
            }
        }

        void Bob_shoots(bool& A_alive, bool& C_alive){
            // 1/2 probability of shooting
            int shoot_target_result;
            bool sucessful_shot;
            shoot_target_result = rand()%10; 

            if(shoot_target_result < Bprob){
                sucessful_shot = true;
            }
            else{
                sucessful_shot = false;
            }
            //Tries to shoot Charlie first, if he's already dead, shoot Aaron.
            if(sucessful_shot == true){
                if(C_alive == true){
                        C_alive = false;
                    }
                    else if(A_alive == true){
                        A_alive = false;
                    }
            }
        }
        void Charlie_shoots(bool& A_alive, bool& B_alive){
            //Tries to shoot Aaron first, if he's already dead, shoot Bob.
            //Always sucessfully kills.
            if(A_alive == true){
                    A_alive = false;
                }
                else if(B_alive == true){
                    B_alive = false;
                }
            
        }

        void Aaron_shoots1(bool& B_alive, bool& C_alive){
            // 1/3 odds of shooting, Srat 1
            int shoot_target_result;
            bool sucessful_shot;
            shoot_target_result = rand()%10; 

            if(shoot_target_result < Aprob){
                sucessful_shot = true;
            }
            else{
                sucessful_shot = false;
            }
            //Tries to shoot Charlie first, if he's already dead, shoot Bob.
            if(sucessful_shot == true){
                if(C_alive == true){
                        C_alive = false;
                    }
                    else if(B_alive == true){
                        B_alive = false;
                    }
            }

        }

        void Aaron_shoots2(bool& B_alive, bool& C_alive){
            
            int shoot_target_result;
            bool sucessful_shot;
            shoot_target_result = rand()%10; 

            if (round == 1){
                sucessful_shot = false;
            }
            else{
                if(shoot_target_result >= Aprob){
                    sucessful_shot = true;
                }
                else{
                    sucessful_shot = false;
                }
            }
        
            //Tries to shoot Charlie first, if he's already dead, shoot Bob.
            if(sucessful_shot == true){
                if(C_alive == true){
                        C_alive = false;
                    }
                    else if(B_alive == true){
                        B_alive = false;
                    }
            }
            round++;
        }

        int duel_strat1(){
            while( at_least_two_alive(A_alive, B_alive, C_alive)){
               if (A_alive){
                Aaron_shoots1(B_alive, C_alive);
               }
                if (B_alive){
                Bob_shoots(A_alive, C_alive);
               }
                if(C_alive){
                Charlie_shoots(A_alive, C_alive);
               }
            }
            
            if(A_alive){
                return 1;
            }
            else if (B_alive){
                return 2;
            }
            else if (C_alive){
                return 3;
            }
        }

        int duel_strat2(){
            while( at_least_two_alive(A_alive, B_alive, C_alive)){
               if (A_alive){
                Aaron_shoots2(B_alive, C_alive); //Will skip first attempt
               }
                if (B_alive){
                Bob_shoots(A_alive, C_alive);
               }
               if(C_alive){
                Charlie_shoots(A_alive, B_alive);
               }
            }
            
            if(A_alive){
                return 1;
            }
            else if (B_alive){
                return 2;
            }
            else if (C_alive){
                return 3;
            }
        }
};

int main(){
    srand(time(0));

    int rounds = 10000;

    int Awins = 0;
    int Bwins = 0;
    int Cwins = 0;
    int winner;

    //Duels Strat 1
    for (int i = 0; i < rounds; i++) {
        duel game;
        
        winner = game.duel_strat1();

        switch (winner){
            case 1:
                Awins++;
                break;
            case 2:
                Bwins++;
                break;
            case 3:
                Cwins++;
                break; 
        }
    }

    cout<< "Strat 1 Results:" << endl;
    cout<< "Aaron won: " << Awins << "/" << rounds << " or " << (static_cast<double>(Awins) / rounds) * 100.0 << endl;
    cout<< "Bob won: " << Bwins << "/" << rounds << " or " << (static_cast<double>(Bwins) / rounds) * 100.0 << endl;
    cout<< "Charlie won: " << Cwins << "/" << rounds << " or " << (static_cast<double>(Cwins) / rounds) * 100.0 << endl;

    //Strat 2
    Awins = 0;
    Bwins = 0;
    Cwins = 0;

    for (int i = 0; i < rounds; i++) {
            duel game;
            
            winner = game.duel_strat2();

            switch (winner){
                case 1:
                    Awins++;
                    break;
                case 2:
                    Bwins++;
                    break;
                case 3:
                    Cwins++;
                    break; 
            }
        }

        cout<< "\n Strat 2 Results:" << endl;
        cout<< "Aaron won: " << Awins << "/" << rounds << " or " << (static_cast<double>(Awins) / rounds) * 100.0 << endl;
        cout<< "Bob won: " << Bwins << "/" << rounds << " or " << (static_cast<double>(Bwins) / rounds) * 100.0 << endl;
        cout<< "Charlie won: " << Cwins << "/" << rounds << " or " << (static_cast<double>(Cwins) / rounds) * 100.0 << endl;

        return 0;

}
*/
