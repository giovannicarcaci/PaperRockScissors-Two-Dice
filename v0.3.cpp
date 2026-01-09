#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <time.h>

using namespace std;

class Gamer{
    private:
        string name;
        int win=0;
        string filename="gamer.txt";

    public:
    int move(){
        int move;
        cin >> move;
        return move;
    }

    void addwin(){
        win++;
    }

    int score(){
        return win;
    }

    string nick(){
        return name;
    }

    void resetwin(){
        win=0;
    }

    void setname(string n){
        name=n;
        filename = "data/"+ name + "_wins.txt";
    }

    void savewins(int content, int round){
        ofstream file(filename,ios::app);
        if(!file) {
            cerr << "Error while opening file";
            return;
        }
        file << round << " " << content << endl;;
        file.close();
    }

    vector<pair<int, int>> loadwins(){
        ifstream file(filename);
        if(!file){
            cerr << "Error while opening file";
            exit(1);
        }

        vector<pair<int, int>> wins;
        int num,r;
        while(file >> r >> num){
            wins.push_back({r,num});
        }

        file.close();
        return wins;
    }
};

class IA{
public:
    int val(int min,int max){
        return rand()% max+min;
    }
};

class Game{
private:
    Gamer& profile;
    IA& ia;
public:
    Game(Gamer& p, IA&i) : profile(p), ia(i) {}; 

    int round;
    int ranqty=0;
    
    void rmoves(){
        cout << "1. Rock 2. Paper 3. Scissor" << endl;
    }
    
    int verifymoves(int moves,int ias){
        if(moves!=ias){
            if(moves==1){ //sasso
                if(ias==2)cout << "IA: paper \n You lose!" << endl;
                else {
                    cout << "IA: scissor \n You win!" << endl;
                    profile.addwin();
                }
            }
    
            if(moves==2){ //carta
                if(ias==3) cout << "IA: Scissor \n You lose!" << endl;
                else {
                    cout << "IA: Rock" << endl;
                    cout << "You win!" << endl;
                    profile.addwin();
                }
    
            }
            if(moves==3){ //forbice
                if(ias==1) cout << "IA: Rock \n You lose!" << endl;
                else {
                    cout << "IA: Paper" << endl;
                    cout << "You win!" << endl;
                    profile.addwin();
                }
            }
        }
        else {
            cout << "IA: " << ias << " TIE!" << endl;
            return 1;
        }

        return 0;
    }

    void playerhistory(){
        vector<pair<int, int>> wins=profile.loadwins();

        cout << "History Wins " << endl;
        for(const auto& h : wins){
            cout << "Round played:" << h.first <<" | Wins: " << h.second << endl;
        }
        cout << endl << "Press ENTER to go back ";
        getchar();
        getchar();

    }

    void menu(){
        cout << "What do you wanna do? " << endl;
        cout << "1. Play " << endl;
        cout << "2. Player History Wins" << endl;
        cout << "0. EXIT" << endl;
    }

    void gamee(){
        cout << "Insert qty of round: " << endl;
        cin >> round;
        int tie=0;

        for(int i=0;i<round;i++){
            srand(time(0));
            cout << "Round: " << ranqty << endl;
    
            rmoves();

            cout << "choose a move: ";
            int moves = profile.move();
    
            int ias;
            ias = ia.val(1,3);
    
            if(verifymoves(moves,ias)==1) tie++;
    
            cout << endl;
            ranqty++;

        }
        
        if((round/2)<profile.score()) cout << "WOW! Good! -= " << profile.score() << " win" << endl;
        else cout << "Ok! You can do better! -= " << profile.score() << " win" << endl;
        if(tie!=0) cout << "tie: " << tie << endl;
        cout << endl;
        profile.savewins(profile.score(),round);
        ranqty=0;
        profile.resetwin();

    }

    void start(){
        cout << "Hi! " << profile.nick() << endl;
        
        int choose=-1;

        while(choose!=0){
            menu();
            cout << "-> ";
            int choose;
            cin >> choose;
            switch(choose){
                case 1: 
                    system("clear");
                    gamee();
                    break;
                case 2: 
                    system("clear");
                    playerhistory();
                    break;
                case 0: exit(1);
                default: 
                    system("clear");
                    cout << "invalid choose" << endl;
            }
        }
    }
};

class Dadi{
    private:
        IA ia;
    public:
        int N;
    
    void sum(){
        int sum=0;
        for(int i=0;i<N;i++){
            cout << "Rolling " << i << ": ";
            int r=ia.val(1,6);
            sum=sum+r;
            r=ia.val(1,6);
            sum=sum+r;

            cout << sum << endl;

            sum=0;
        }
    }

    void getN(int n){
        N=n;
    }

    void start(){
        cout << "Hi!, insert number of rolls: ";
        int r;
        cin >> r;

        getN(r);
        sum();
    }
};

class Cardinal{
    private:
        Gamer player; 
        IA ia;
        Dadi dado;
        Game game;
    public:
        Cardinal() : game(player,ia) {}
        void setprofile(){
            cout << "login: " << endl;
            string name; cin >> name;
            player.setname(name);
        }
        
        void defaultUser(){
            player.setname("giova");
        }

        int prmenu(){ //print / request menu
            cout << endl;
            cout << "1. Paper Rock Scissor \n2. Roll 2 dice \n0. EXIT";
            cout << "\nChoose your game --> ";
            int choose=-1;
            cin >> choose;

            return choose;

        }

        void menu(){
            int choose=-1;

            while(choose!=0){
                choose=prmenu();

                switch (choose){
                    case 1:
                        game.start();
                        break;
                    
                    case 2:
                        dado.start();
                        break;
                    
                    case 0: exit(1);
                    
                    default:
                        break;
                    }

            }

        }

        void start(){
            setprofile();
            //defaultUser();
            menu();
        }

};

int main(){
    system("clear");
    srand(time(0));

    Cardinal gameController;
    gameController.start();
}