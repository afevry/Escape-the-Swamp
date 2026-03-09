#include <iostream>
#include <string>
#include <random>
#include <iomanip>
#include <cmath>

using namespace std;

//method prototypes
void displayMenu();
void displayRules();
void createMap(char[5][5]);
void displayMap(char[5][5]);
bool rangerMove(int, int, int, int);
bool dangerFight(int, int, int&, char[5][5], int dex = 0);
bool gameOver(int, int, int);


int main(){
    //necessary variables
    int choice;
    char restart;  
    bool gameGoing = true;

    //intro
    cout << "\nLost in the everyglades ..." << endl;
    cout << "\n^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^" << endl;
    cout << "\n> Ranger! I've been awating your arrival... A group of tourists dared to temp fate and wander into the everglades.\n"
        << "> Now, it is up to you to rescue these poor folk before time runs out or worse... But be ware, the swamp doesn't take too kindly to outsiders.\n"
        << "> So.. will you play and be a hero or give in and let the tourists fate hang in the balance?" << endl << endl;
    cout << "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^" << endl;


    do {
        //more variables
        bool gamePlay = true;

        //display menu and save user choice for switch statement
        displayMenu();
        cin >> choice;

        switch(choice){

            //displays game rules
            case 1:{
                displayRules();
                break;
            }

            //starts the game play
            case 2: {
                cout << "\n> Ranger, your courage will not go unnoticed... Hurry, make your first move." << endl;

                //creates the game map and parallel map that will contain the dangers
                char map[5][5] = {{'R', '*', '*', '*', '*'},
                                  {'*', '*', '*', '*', '*'},
                                  {'*', '*', '*', '*', '*'},
                                  {'*', '*', '*', '*', '*'},
                                  {'*', '*', '*', '*', 'T'}};
                char danMap[5][5] = {' '};

                int gong = 12; //sets timer to 12
                int cr = 0, cc = 0; //tracls current position of ranger

                createMap(danMap); //creates the map of dangers
                
                int nr, nc, dex;
                

                //runs the game until time is over or time runs out
                while(gamePlay){
                    
                    //displays map and lets player know the remaining gongs
                    displayMap(map);
                    cout << "\nGongs left: " << gong << endl;

                    //prompt for and validated the player move
                    do{
                        cout << "\nEnter your next move (row & col): ";
                        cin >> nr >> nc;

                    }while(!rangerMove(cr, cc, nr, nc));

                    //if the user moves to a spot with danger, calls wait/fight function
                    if(danMap[nr][nc] == 'D'){

                        //if the player moved make sure the inital pos is now blank
                        if(dangerFight(nr, nc, gong, map)){
                            map[nr][nc] = 'R';
                            map[cr][cc] = ' ';

                            danMap[nr][nc] = ' ';

                            //makes sure next move works(?)
                            cr = nr;
                            cc = nc;
                        }


                    }
                    else if(map[nr][nc] == 'A'){
                        dangerFight(nr, nc, gong, map, 0);
                    }
                    else if(map[nr][nc] == 'M'){
                        dangerFight(nr, nc, gong, map, 1);
                    }
                    else if(map[nr][nc] == 'S'){
                        dangerFight(nr, nc, gong, map, 2);
                    }
                    else if(map[nr][nc] == 'P'){
                        dangerFight(nr, nc, gong, map, 3);
                    }
                    else{ //normal move

                        //moves the ranger to new position and makes the previous one blank
                        map[nr][nc] = 'R';
                        map[cr][cc] = ' ';

                        //decreases gongs of time by one
                        gong--;

                        cout << "> You have moved! Keep it up, ranger... I can almost hear the toursists calling to you.\n" << endl;
                        cout << "\n\t---------------------------------------------------------------\n" << endl;

                        //updates player positon
                        cr = nr;
                        cc = nc;

                    }

                    //checks if time ran out or player has made it to tourists
                    if(gameOver(nr, nc, gong)){
                        gamePlay = false;

                        //asks if player woudl like to play again     
                        cout << "\nWould you like to start over (y or n)? ";
                        cin >> restart;

                        //if no terminates game loop
                        if(restart == 'n'){
                            cout << "> Ok, bye Range!\n" << endl;
                            gameGoing = false;
                        }

                        break;
                    }


                }

                break;
            }

            //if user choses to quit game displays ending message
            case 3: {
                cout << "\n> Poor tourists.. May their souls rest in peace and your position revoked.." << endl;
                gameGoing = false;
                break;
            }

            //input validation
            default:
                cout << "\n> Ooops... Invalid input, try again Ranger." << endl;

        }

    } while(gameGoing);

    return 0;
}

//prints out the menu
void displayMenu(){

    cout << "\nThere is no time to waste! Choose your next steps:" << endl;
    cout << "\t 1. See Rules" << endl
         << "\t 2. Play Game" << endl
         << "\t 3. Quit (lame)" << endl;
    cout << "Chosen Path: ";
    
}

//prints out the game rules
void displayRules(){

    char map[5][5] = {{'R', '*', '*', '*', '*'},
                     {'*', '*', '*', '*', '*'},
                     {'*', '*', '*', '*', '*'},
                     {'*', '*', '*', '*', '*'},
                     {'*', '*', '*', '*', 'T'}};

   cout << "\n^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^" << endl;
   cout << "\n > You (R) are currently here... Follow the map by entering the row [space] column of the spaces around you." << endl
        << "   To win you must reach the tourists (T) and rescure them from death... Before your 12 gongs of time are up." << endl << endl;
    
    displayMap(map); //prints the map to show the user what the map will look like and the starting positions
    cout << "Gongs Left: 12\n" << endl;

    cout << "\n> One move only costs you one gong of time.\n\t Gongs Left: 11\n" << endl;

    cout << "> Danger will find you along the way. When it does, you must chose to fight, hide, or wait.\n" << endl;
    cout << "> If you wait: \n\t You will moved to your chosen position, but lose 5 gongs of time..\n\t Gongs Left: 6\n" << endl;
    cout << "> If you fight and win: \n\t You will move to your chosen position and lose 2 gongs of time..\n\t Gongs Left: 4\n" << endl;
    cout << "> If you fight and lose though: \n\t You will get kicked back to your initial cell with 3 less gongs of time and the danger lives.\n\t Gongs Left: 1\n" << endl;

    cout << "\n> Remeber ranger... The fate of the tourists rests in your hands." << endl;
    cout << "\n^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^" << endl;

}

//formats the dangers in the game map array
void createMap(char danger[5][5]){

    //create random engine and distribution obj for randomization
    random_device engine;
    uniform_int_distribution<int> randomInt(0, 4);


    for(int i = 0; i < 10; i++){ //create 10 dangers 

        //creates random column and row to place dangers
        int col = randomInt(engine);
        int row = randomInt(engine);

        //if current pos already has a danger or is the ranger/tourists pos, change coords
        while(danger[row][col] == 'D' || (row == 0 && col == 0) || (row == 4 && col == 4)){

            //new coords created
            col = randomInt(engine);
            row = randomInt(engine);
        }

        //places the danger at the validated coords
        danger[row][col] = 'D';

    }

}

//prints the game map array
void displayMap(char map[5][5])
{

    //print column numbers
    cout << endl << setw(7) << "0" << right << setw(4) << "1" << setw(4) << "2" << setw(4) << "3" << setw(4) << "4" << endl;


    //print out map and row numbers
    for(int i = 0; i < 5; i++){
        cout << " " << i << "  |";
        for(int j = 0; j < 5; j++){
            cout << " " << map[i][j] << " |";
        }
        cout << endl;
    }

}

bool rangerMove(int curR, int curC, int newR, int newC){

    //makes sure move is legal
    if(abs(newR - curR) > 1 || abs(newC - curC) > 1){
        cout << "\nSorry ranger... Your legs are not tall enough to make this move.\nYou're wasting time... try again." << endl;
        return false;
    }

    if(newR == curR && newC == curC){
        cout << "\nRanger, dont just stand here! Make your move...." << endl;
        return false;
    }
    
    return true;
}

bool dangerFight(int newR, int newC, int &gongs, char map[5][5], int dex){

    //set up random engine and dsitrubution object to randomly select danger
    random_device engine;
    uniform_int_distribution<int> randomInt(0, 3);
    uniform_int_distribution<int> fightOdds(0, 1);

    //randomly choises the danger and odds of wining the fight
    int dexOfDan;

    if(dex == 0){ //if deault value is used then random index
        dexOfDan = randomInt(engine);
    }
    else{ //if rematch
        dexOfDan = dex;
    }

    bool fight = fightOdds(engine);

    int choice; //player option

    //sets list of dangers
    char dangerAb[] = {'A', 'M', 'S', 'P'};
    string dangerLi[] = {"Hungry Aligator", "Swarm of Giant Mosquitoes", "Venomous Spider", "Python"};

    //sets warning to ranger
    string warning[] = {"Oh no, look over there!", "Watch out!", "Ranger be careful!", "AHH!"};

    //alerts ranger of danger and prompts for move
    cout << "\n> " << warning[dexOfDan] << " There is a " << dangerLi[dexOfDan] << " ahead." << endl;
    cout << "\nQuick! Choose your next move: " << endl
        << "\t 1. Wait until the " << dangerLi[dexOfDan] << " leaves?" << endl
        << "\t 2. Take your chances and Fight?" << endl;

    //do while the user choie is invalid
    bool userC = true;
    do{
        cout << "Next move : ";
        cin >> choice; //saves user input 

        switch(choice){
            case 1:{ //if the ranger choses to wait the adance and lose 5 gongs
                cout << "\nThat was cowardly... but the " << dangerLi[dexOfDan] << " left. Time is of the essence!" << endl;
                cout << "\n\t---------------------------------------------------------------\n" << endl;
                gongs -= 5;

                userC = false; //if the move happens do no repeat
                return true; // player advanced
                break;
            }
            

            case 2: { //ranger chooses to fight 
                if(fight){ //if they in advance and lose 2 gongs
                    cout << "\nSo strong! You gambled and won... Advance!" << endl;
                    cout << "\n\t---------------------------------------------------------------\n" << endl;
                    gongs -= 2;

                    return true; // player advanced
                }
                else{
                    cout << "\nYeouch... That looks painful. The danger won, mayber next time?" << endl;
                    cout << "\n\t---------------------------------------------------------------\n" << endl;
                    gongs -= 3;

                    //reveals danger
                    map[newR][newC] = dangerAb[dexOfDan];

                    return false; //player did not advance;
                }

                userC = false; //if the move happens do no repeat
                break;
            }

            default: { //input validation
                cout << "\nUhhh.... I do not quite understand, ranger? Try again..." << endl;
            } 
        }
    }while(userC);

    return true;
    
}

//fix dialogue later
bool gameOver(int R, int C, int gongs){

    //checks if gongs is still above or at 0 and if they were moving to the tourists
    if(gongs >= 0 && (R == 4 && C == 4)){ //if yes displays winning message and returns true

        cout << "\n^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^" << endl;
        cout << "Gongs Left: " << gongs << endl;
        cout << "\n> Tourists: AHHHHHHH Thank you ranger for saving us!!! If it had been any longer I do not know what would have happened... We are forver in debt" << endl;
        cout << "\nCongraulations Ranger! You have completed your task and changed the fate of the tourists. You will forver be known as the master of the swamp!" << endl;
        cout << "\n^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^" << endl;

        return true;
    }

    //checks if gongs is at or below zero
    if(gongs <= 0){ //if yes displays losing message and returns true

        cout << "\n^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^" << endl;
        cout << "Gongs Left: 0" << endl;
        cout << "\nranger you ran out of time.. who knows what happened to those tourists now." << endl;
        cout << "\n> Here lies the soul of the Tourists. May they lives taken too soon from us forever rest in piece... We shall miss them dearly.\nMaybe in the future we will find the master of the swamp..." << endl;
        cout << "\n^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^" << endl;

        return true;
    }

    return false;
}