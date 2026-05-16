#include <iostream>
#include <string>
using namespace std;

enum enGamechoices { Stone =1 ,  Paper =2 ,  Scissors =3};
enum enWinner {Player=1 , Computer=2 , Draw=3};

int RandomNumber(int From , int To){

    int RandomNumber;

    RandomNumber = rand() % (To - From + 1) + From;

    return RandomNumber;
}

short ReadHowManyRounds(){
    int Number;
    cout<<"How many rounds 1 to 10 ?"<<endl;
    cin>>Number;

    return Number;
} 

int ReadPlayerChoice(){
    
    int PlayerChoice;
    cout<<"Your Choice : [1]:Stone , [2]:Paper , [3]:Scissors ?"<<endl;
    cin>>PlayerChoice;
    return PlayerChoice;
}

int GetComputerChoice(){

    int ComputerChoice = RandomNumber(1,3);

    return ComputerChoice;
}


enWinner Round_Winner(int PlayerChoice , int ComputerChoice ){



                 if (PlayerChoice == ComputerChoice) {

                        return enWinner::Draw;
                }
                 else if ((PlayerChoice == enGamechoices::Stone && ComputerChoice == enGamechoices::Scissors) ||  
                          (PlayerChoice == enGamechoices::Paper && ComputerChoice == enGamechoices::Stone) ||  
                          (PlayerChoice == enGamechoices::Scissors && ComputerChoice == enGamechoices::Paper)) 
                  { 
                        return enWinner::Player;
                }
                 else {
                        return enWinner::Computer;
                   } 

}

void RoundResultScreen(int PlayerChoice  , int ComputerChoice , enWinner RoundWinner){
    
    string SplayerChoice="";
    string ScomputerChoice="";
    string SroundWinner="";
    
    if (PlayerChoice == 1) SplayerChoice = "Stone";
else if (PlayerChoice == 2) SplayerChoice = "Paper";
else if (PlayerChoice == 3) SplayerChoice = "Scissors";

if (ComputerChoice == 1) ScomputerChoice = "Stone";
else if (ComputerChoice == 2) ScomputerChoice = "Paper";
else if (ComputerChoice == 3) ScomputerChoice = "Scissors";

   enWinner WinnerRound = Round_Winner(PlayerChoice , ComputerChoice);

   if(WinnerRound == enWinner::Player){
        SroundWinner="Player";
   }else if(WinnerRound == enWinner::Computer){
        SroundWinner = "Computer";
   }else{
        SroundWinner = "No winner";
   }



    cout<<"Player  Choice : "<<SplayerChoice<<endl;
    cout<<"Computer Choice : "<<ScomputerChoice<<endl;
    cout<<"Round Winner : "<<SroundWinner<<endl;
}




enWinner GameWinner(int PlayerTimeWon , int ComputerTimeWon){

     

            if(PlayerTimeWon>ComputerTimeWon){
                return enWinner::Player;
            }else if (PlayerTimeWon<ComputerTimeWon){
                return enWinner::Computer;
            }else{
                return enWinner::Draw;
            }

}

void ColorScreen(enWinner RoundWinner)
{
    if(RoundWinner == enWinner::Player){
        system("color 2F");
    }else if(RoundWinner == enWinner::Computer){
        system("color 4F");
    }else{
        system("color 6F");
    }
}


void GameOverScreen(){

    cout<<"        ------------------------------------------"<<endl;
    cout<<"                  +++ G a m e O v e r +++        "<<endl;
    cout<<"        ------------------------------------------"<<endl;

}


void GameResult(int GameRound , int PlayerTimeWin , int ComputerTimeWin , int DrawTime , enWinner GameWinnerr){

            enWinner enumGameWinner= GameWinner(PlayerTimeWin , ComputerTimeWin);
            string SGameWinner = "";
            
            if(enumGameWinner == enWinner::Player){
                    SGameWinner="Player";
            }else if(enumGameWinner == enWinner::Computer){
                    SGameWinner = "Computer";
            }else{
                    SGameWinner = "No Winner";
            }

            cout<<"_____________________[ Game Results ]____________________"<<endl;
            cout<<"Game Rounds        : "<<GameRound-1<<endl;
            cout<<"Player won times   : "<<PlayerTimeWin<<endl;
            cout<<"Computer won times : "<<ComputerTimeWin<<endl;
            cout<<"Draw times         : "<<DrawTime<<endl;
            cout<<"Game winner       : "<<SGameWinner<<endl;
            cout<<"________________________________________________________"<<endl;
}



void StartGame(){

        

        int NumberOfRounds = ReadHowManyRounds();
        string RoundWinner;

        int PlayerTimeWon=0;
        int ComputerTimeWon=0;
        int DrawTime =0 ;
        int GameRound=0;


    for( GameRound=1 ; GameRound <=NumberOfRounds ; GameRound++ ){

        cout<<"Round ["<<GameRound<<"] begins:"<<endl;
        int PlayerChoice = ReadPlayerChoice(); 
        int ComputerChoice =   GetComputerChoice();

        enWinner enumRoundWinner = Round_Winner(PlayerChoice , ComputerChoice );

        if(enumRoundWinner == enWinner::Player){
            PlayerTimeWon++;
        } else if (enumRoundWinner == enWinner::Computer){
            ComputerTimeWon++;
        }else{
            DrawTime++;
        }

        
         ColorScreen(enumRoundWinner);

        cout<<"_____________________Round ["<<GameRound<<"]__________________________"<<endl;
        RoundResultScreen(PlayerChoice , ComputerChoice , enumRoundWinner);
        cout<<"________________________________________________________"<<endl;

    }

           enWinner FinalWinner = GameWinner(PlayerTimeWon , ComputerTimeWon);


            cout<<"\n";
            GameOverScreen();
            cout<<"\n";

            GameResult(GameRound , PlayerTimeWon , ComputerTimeWon , DrawTime , FinalWinner);

        

}

void ResetGame(){

    
    

    char UserAnswer;
    cout<<"Do you want to play again Y/N ? "<<endl;
    cin>>UserAnswer;

    if(UserAnswer=='Y' || UserAnswer=='y'){
        
        system("cls");
        system("color 0F");

        StartGame();
        ResetGame();

    }else if(UserAnswer=='N' || UserAnswer=='n'){
       
        system("cls");
        cout<<"The end... Thank you for your participation."<<endl;
        system("color 0F");
    }

}

int main(){

    srand((unsigned) time(NULL));


    StartGame();
    ResetGame();



    return 0;
}