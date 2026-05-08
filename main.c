#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

//Name Sorname: Efe Özgür
//ID: 2638104

//Questions:
//Question 1: Which loop type did you use, pre-test or post-test? What is the difference between pre-test and post test loop?
//Answer: I used pre-test loop (while, for) first I checked the condition before loop starts.(valid for all assignment)

//int roll_a_dice()
//Question 2: What is the datatype of the random number you generated in this function?
//Answer: data types of random numbers is int (1-6)

//int play_user(int target)
//Question 3: What is the return type of this function that you used? Why?
//Answer: It is 'int' because it returns the round's total score to the main function for score calculation. We don't need float point numbers for calculating the score

//function prototypes
int roll_a_dice ();
int play_computer(int target);
int play_user(int target);
void scoresheet(int, int);
int calculate_score(int dice1, int dice2, int target);
int decide();

int roll_a_dice(){
    int dice=(rand()%6)+1;
    return dice;
}

int decide(){ // I wanted to use that helper function to decide who is starting first to game
    int p1,p2,c1,c2;
    int sumcomputer=0,sumplayer=0;
    while(sumcomputer==sumplayer){
        p1=roll_a_dice();
        p2=roll_a_dice();
        sumplayer=p1+p2;
        c1=roll_a_dice();
        c2=roll_a_dice();
        sumcomputer=c1+c2;
    }
    if(sumplayer>sumcomputer){
        printf("\nI have rolled the dice and got %d and %d!", c1, c2);
        printf("\nI have rolled the dice for you, and you got %d and %d!", p1, p2);
        return 1;
    }
    else{
        printf("\nI have rolled the dice and got %d and %d!", c1, c2);
        printf("\nI have rolled the dice for you, and you got %d and %d!", p1, p2);
        return 0;
    }
}

int play_computer(int target) {
    printf("\nRound %d -- My Turn: (Target = %d)",(target-1),target); //first computer rolls
    int d1,d2;
    int finalscore = 0;
    d1=roll_a_dice();
    d2=roll_a_dice();
    printf("\nI rolled them and I got");
    printf("\n->[dice1]=%d,[dice2]=%d",d1,d2);

    finalscore = calculate_score(d1, d2, target); //we calculate score

    int counter=2;
    while (counter > 0 && (finalscore == 0) && (d1+d2) == (target - 1)) { //then we control if computer is rerolling or not(if computer = target-1->reroll)
        printf("\nRolled again!");
        d1 = roll_a_dice();
        d2 = roll_a_dice();
        printf("\n->[dice1]=%d,[dice2]=%d", d1, d2);
        finalscore = calculate_score(d1, d2, target);
        counter--;
    }
    printf("\nMy score: %d",finalscore);// after round 1-> computers score
    return finalscore;
}

int play_user(int target) {
    printf("\nRound %d -- Your Turn: (Target = %d)", (target- 1), target);
    int d1, d2;
    int final_score = 0;
    char choice='Y';//we assume choice is y at first. and we start with 1st roll
    d1=roll_a_dice();
    d2=roll_a_dice();

    printf("\nYou got -> [Dice 1]: %d [Dice 2]: %d", d1, d2);
    final_score = calculate_score(d1, d2, target);
    printf("\nYour score: %d Total score: %d", final_score, final_score); //first roll finished (similar with computer)

    int counter= 2;

    while (counter > 0 && (choice == 'Y' || choice == 'y')) {//we are rerolling and check the choice y or n, counter=2 becaouse at most we can roll 3 times
        printf("\nShall I roll for you again (Y/N)? ");
        scanf(" %c",&choice);

        while ((choice != 'Y') && (choice != 'y') && (choice != 'N') && (choice != 'n')) {//we check invalid choices and ask for choice again
            printf("Invalid input, Try Again!\nShall I roll for you again (Y/N)? ");
            scanf(" %c", &choice);
        }
        if (choice == 'Y' || choice == 'y') {
            d1 = roll_a_dice();
            d2 = roll_a_dice();
            printf("\nYou got -> [Dice 1]: %d [Dice 2]: %d", d1, d2);

            // Ardışık puanlama mantığı (GÜNCELLENDİ)
            int current_roll_score = calculate_score(d1, d2, target);

            if (current_roll_score > 0)
                final_score += current_roll_score; // we rerolled and got target again and score doubled
            else
                final_score = 0; // we rerolled and its not target this time. we directly get zero

            printf("\nYour score: %d Total score: %d", current_roll_score, final_score);
            counter--;
            if (counter == 0) printf("\nNo more rolls left!");
        }
    }
    return final_score; //we need the final round score for scoresheet
}

void scoresheet(int computer_total, int player_total) {
    printf("\nOur scoresheet after round:");
    printf("\n-------------------------------------------------------------");
    printf("\nMy score    Your score");
    printf("\n%d           %d\n", computer_total, player_total);
    printf("\n-------------------------------------------------------------");//Our amazing scoresheet is here
}

int calculate_score(int dice1, int dice2, int target) {
    if ((dice1 + dice2) == target)
        return target;
    else
        return 0;
}

int main(void) {
    srand(time(NULL));// its important for different rollings and results
    printf("Welcome to Chicago game.\nLet's get started!");

    int rounds;
    printf("\nHow many rounds would you like to play?: ");
    scanf("%d",&rounds);

    while(rounds > 11 || rounds < 1){
        printf("\n%d is an invalid number of rounds, maximum valid number of rounds is 11. Try Again.",rounds);
        printf("\nHow many rounds would you like to play? ");
        scanf("%d",&rounds);
    }

    int turn = decide();//with our decide function whe know who is starting(1 or 0)
    int user_total = 0, comp_total= 0;

    for(int r =1; r <= rounds; r++) { // this loop is controlling rounds
        int current_target= r + 1;
        if(turn == 1){
            user_total += play_user(current_target);
            comp_total += play_computer(current_target);
        }
        else
        {
            comp_total += play_computer(current_target);
            user_total += play_user(current_target);
        }
        scoresheet(comp_total, user_total);//after every round we print scoresheet
    }

    if (user_total > comp_total) printf("\nYOU ARE THE WINNER!!"); //and finally we decide who is winner
    else if (comp_total > user_total) printf("\nI AM THE WINNER!!");
    else printf("\nNO WINNER FOR THIS GAME!");

    return 0;
}