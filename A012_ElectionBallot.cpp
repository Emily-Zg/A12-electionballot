#include <iostream>
#include <fstream>
#include <cstdlib>
#include <vector>
using namespace std;

double penny = 0;
double skip = 0;
double sue = 0;
double proposition17_y = 0;
double proposition17_n = 0;
double measure1_y = 0;
double measure1_n = 0;
double measure2_y = 0;
double measure2_n = 0;
double totalVoters = 0;


double pennyPercentage;
double skipPercentage;
double suePercentage;
double propositionYPercentage;
double propositionNPercentage;
double measure1YPercentage;
double measure1NPercentage;
double measure2YPercentage;
double measure2NPercentage;


class Voter {
    public:
        Voter() {
            voterID = 0;
        }
        Voter(int ID, string userVote) {
            voterID = ID;
            ballot = userVote;
        }
        Voter(const Voter& other) {
            isvoted = other.isvoted;
            voterID = other.voterID;
            ballot = other.ballot;
            Mayor = other.Mayor;
            proposition17 = other.proposition17;
            measure1 = other.measure1;
            measure2 = other.measure2;
        }

        friend void update_ballot(Voter userballot){
            for (int i = 0; i < 4; i++){
                switch(userballot.ballot[i]) {
                        case 'A': {
                            penny++;
                            userballot.Mayor = "Penny Pincher";
                            break;
                        }

                        case 'B': {
                            skip++;
                            userballot.Mayor = "Skip Dover";
                            break;
                        }

                        case 'C': {
                            sue++;
                            userballot.Mayor = "Sue Perman";
                            break;
                        }

                        case 'D': {
                            proposition17_y++;
                            userballot.proposition17 = "Yes";
                            break;
                        }

                        case 'E': {
                            proposition17_n++;
                            userballot.proposition17 = "No";
                            break;
                        }

                        case 'F': {
                            measure1_y++;
                            userballot.measure1 = "Yes";
                            break;
                        }

                        case 'G': {
                            measure1_n++;
                            userballot.measure1 = "No";
                            break;
                        }

                        case 'H': {
                            measure2_y++;
                            userballot.measure2 = "Yes";
                            break;
                        }

                        case 'I': {
                            measure2_n++;
                            userballot.measure2 = "No";
                            break;
                        }
                    }
                }

        }
        void calculatePercentages() {
            pennyPercentage = penny / (penny + skip + sue) * 100;
            skipPercentage = skip / (penny + skip + sue) * 100;
            suePercentage = sue / (penny + skip + sue) * 100;
            propositionYPercentage = proposition17_y / (proposition17_y + proposition17_n) * 100;
            propositionNPercentage = proposition17_n / (proposition17_y + proposition17_n) * 100;
            measure1YPercentage = measure1_y / (measure1_y + measure1_n) * 100;
            measure1NPercentage = measure1_n / (measure1_y + measure1_n) * 100;
            measure2YPercentage = measure2_y / (measure2_y + measure2_n) * 100;
            measure2NPercentage = measure2_n / (measure2_y + measure2_n) * 100;

        }
        friend ostream& operator <<(ostream& outs, const Voter& a) {
            outs << "(" << a.voterID << ", " << a.ballot << ")";
            return outs;
        }
        friend void printVoterInfo(Voter v);

        friend void printPercentages(Voter v){
            cout << "=== Vote Totals ===" << endl;
            cout << "Mayor: " << endl;
            cout << "   " << "A. Pincher, Penny  : " << pennyPercentage << "%" << endl;
            cout << "   " << "B. Dover, Skip     : " << skipPercentage << "%" << endl;
            cout << "   " << "C. Perman, Sue     : " << suePercentage << "%" << endl;
            cout << endl;
            cout << "Proposition 17: " << endl;
            cout << "   " << "D. Yes             : " << propositionYPercentage << "%" << endl;
            cout << "   " << "E. No              : " << propositionNPercentage << "%" << endl;
            cout << endl;
            cout << "Measure 1:" << endl;
            cout << "   " << "F. Yes             : " << measure1YPercentage << "%" << endl;
            cout << "   " << "G. No              : " << measure1NPercentage << "%" << endl;
            cout << endl;
            cout << "Measure 2: " << endl;
            cout << "   " << "H. Yes             : " << measure2YPercentage << "%" << endl;
            cout << "   " << "I. No              : " << measure2NPercentage << "%" << endl;
            cout << endl;
            cout << "Penny: " << penny << endl;
            cout << "Skip: " << skip << endl;
            cout << "Sue: " << sue << endl;
            cout << "Proposition 17 Y: " << proposition17_y << endl;
            cout << "Proposition 17 N: " << proposition17_n << endl;
            cout << "Measure1 Y: " << measure1_y << endl;
            cout << "Measure1 N: " << measure1_n << endl;
            cout << "Measure2 Y: " << measure2_y << endl;
            cout << "Measure2 N: " << measure2_n << endl;
            cout << totalVoters;
        }

        void getVoterInfo(int num);


    private:
        bool isvoted = false;
        int voterID;
        string ballot;
        string Mayor;
        string proposition17;
        string measure1;
        string measure2;
};

vector<Voter> v;

void printVoterInfo(Voter v) {
    cout << "Voter ID number: " << v.voterID << endl;
    cout << "Voter votes: " << v.ballot << endl;
}

void Voter::getVoterInfo(int num) {
    if ((num > (totalVoters - 1)) || (num <= 0)) {
        cout << "Invalid Voter";
    }
    else {
        printVoterInfo(v[num - 1]);
    }
}

void tallyVoters(Voter voter) {
    totalVoters++;
    v.push_back(voter);
}


int main(){
    Voter v1;
    string userFile;
    cout << "Enter the file youd like to check: ";
    cin >> userFile;
    std::ifstream inputFile(userFile); // Open your file
    int ID;
    std::string votes;

    // The loop continues as long as a number and string are successfully read
    while (inputFile >> ID >> votes) {
        // Process each line here
        std::cout << "ID: " << ID << ", Votes: " << votes << std::endl;
        Voter v(ID, votes);
        tallyVoters(v);
        update_ballot(v);
        v.calculatePercentages();
    }

    printPercentages(v1);
    
    string input;
    cout << "Would you like to see a participants info? (y/n): ";
    cin >> input;
    
    while(input == "y" || input == "Y") {
        int num;
        cout << "Who would you like to see? ";
        cin >> num;
        v1.getVoterInfo(num);
        cout << "Would you like to do it again? (y/n): ";
        cin >> input; 
    }

    return 0;
}