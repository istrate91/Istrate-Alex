#include<iostream>
#include<cstdlib>
#include<ctime>

using namespace std;

int main(){
srand(time(0));
int Randomnumber = rand() % 101;
int guess,attempts = 10;
   cout<<"Welcome to Guess the Number Game!"<<endl;
    cout<<"Guess a number between 0 and 100. You have "<<attempts<<" attempts."<<endl;
while(attempts > 0){
       cout<<"Attempts left"<<"   "<<attempts<<endl;
       cout<<"Enter your guess: ";
    cin>>guess;
    attempts--;
    if(guess > Randomnumber){
        cout<<"Too high! Try again."<<endl;
    }
    else if(guess < Randomnumber){
        cout<<"Too low! Try again."<<endl;
    }
    else{
        cout<<"Congratulations! You guessed the number in "<<(10 - attempts)<<" attempts."<<endl;
        break;
    }
}
if(attempts == 0){
        cout<<"Sorry You lost , you've run out of attempts. The number was "<<Randomnumber<<"."<<endl;
}
return 0;
}