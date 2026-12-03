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

            if(shoot_target_result > Aprob){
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
               else if (B_alive){
                Bob_shoots(A_alive, C_alive);
               }
               else if(C_alive){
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
               else if (B_alive){
                Bob_shoots(A_alive, C_alive);
               }
               else if(C_alive){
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

    int rounds = 100;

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

