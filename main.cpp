#include <iostream>
#include <map>
#include <set>
#include <vector>

using namespace std;

//using Infected = map<string, int>;


struct Infected {
    map<string, int> curr_state;
    string default_infection = "";
    int inf_count =0;
    bool kitores_marker=false;

    Infected(){};

    Infected(string virus) {
        default_infection = virus;
        curr_state[virus]=0;
    }

    void increment(string virus) {
        if (curr_state[virus]<3) {
            curr_state[virus]++;
            inf_count++;
            kitores_marker=false;
        }
        else {
           kitores_marker= true;
        }
    }
    void increment_def_infection(){
        if (default_infection =="") {
            return;
        }
        increment(default_infection);
    }
    void cure(string virus) {
        if (curr_state[virus]>1) {
            curr_state[virus]--;
            inf_count--;
        }
    }

};

class Pandemic {
    map<string, set<string>> varos_kapcsolatok;
    map<string, Infected> varosi_virusok;
    //set<string> infections;

public:
    void uj_varos(string varos, string virus) {
        varosi_virusok[varos] = Infected(virus);

    }
    void uj_kapcsolat(string origin_varos, string connection_varos) {
        varos_kapcsolatok[origin_varos].insert(connection_varos);
        varos_kapcsolatok[connection_varos].insert(origin_varos);
    }
    void fertozes(string varos) {
        varosi_virusok[varos].increment_def_infection();
        if (varosi_virusok[varos].kitores_marker) {
            kitores(varos);
        }
    }

    void kitoreses_fertozes(string varos, string virus) {
        varosi_virusok[varos].increment(virus);
    }

    void allapot_kiir() {
        for (auto varos: varosi_virusok) {
            if (varos.second.inf_count>0) { //!varos.second.curr_state.empty() &&
                cout<<varos.first<<"> ";
            }
            else{continue;}
            for (auto inf: varos.second.curr_state) {
                if (inf.second>0) {
                    cout<<inf.first<<": "<<inf.second<<",";
                }
            }//<<varos.second.curr_state
            cout<<endl;
        }
        cout<<endl;
    }

    void fertozes_kezelese(string varos, string virus) {
        varosi_virusok[varos].cure(virus);
    }

    void kitores(string varos) { //, string virus
        varosi_virusok[varos].kitores_marker = false;
        string virus = varosi_virusok[varos].default_infection;

        for (auto szomszed : varos_kapcsolatok[varos]) {
            kitoreses_fertozes(szomszed, virus);
        }
    }


};

int main()
{
    Pandemic p;
    p.uj_varos("London", "CODA-45");
    p.uj_varos("New York", "H1N1");
    p.uj_varos("Budapest", "CODA-45");
    p.uj_varos("Peking", "SARS-CoV-2");
    p.uj_kapcsolat("London", "Budapest");
    p.uj_kapcsolat("London", "New York");
    p.uj_kapcsolat("London", "Peking");
    p.uj_kapcsolat("Peking", "New York");
    p.uj_kapcsolat("Peking", "Budapest");
    p.fertozes("Budapest");
    p.fertozes("Budapest");
    p.fertozes("New York");
    p.fertozes("New York");
    p.fertozes("New York");


    p.allapot_kiir();
    //CODA-45 jelenlet> Budapest: 2, London: 0,
    //H1N1 jelenlet> New York: 3,
    //SARS-CoV-2 jelenlet> Peking: 0,
    ///vagy
    // Budapest> CODA-45: 2,
    // New York> H1N1: 3,


    p.fertozes("Budapest");
    p.allapot_kiir();
    //CODA-45 jelenlet> Budapest: 3, London: 0,
    //H1N1 jelenlet> New York: 3,
    //SARS-CoV-2 jelenlet> Peking: 0,
    ///vagy
    // Budapest> CODA-45: 3,
    // New York> H1N1: 3,

    p.fertozes("Budapest");
    p.fertozes("New York");
    p.allapot_kiir();
    //CODA-45 jelenlet> Budapest: 3, London: 1, Peking: 1,
    //H1N1 jelenlet> London: 1, New York: 3, Peking: 1,
    //SARS-CoV-2 jelenlet> Peking: 0,
    ///vagy
    // Budapest> CODA-45: 3,
    // London> CODA-45: 1, H1N1: 1,
    // New York> H1N1: 3,
    // Peking> CODA-45: 1, H1N1: 1,

    p.fertozes_kezelese("London", "CODA-45");
    p.fertozes_kezelese("New York", "H1N1");
    p.allapot_kiir();
    //CODA-45 jelenlet> Budapest: 3, London: 0, Peking: 1,
    //H1N1 jelenlet> London: 1, New York: 2, Peking: 1,
    //SARS-CoV-2 jelenlet> Peking: 0,
    ///vagy
    // Budapest> CODA-45: 3,
    // London> H1N1: 1,
    // New York> H1N1: 2,
    // Peking> CODA-45: 1, H1N1: 1,


    return 0;
}