#include <algorithm>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;
using i64 = int64_t;

struct Project { string id, name; i64 cost; int score; bool city; };
struct Result { vector<int> selected; i64 cost = 0; int score = 0; double ms = 0; };

vector<string> fields(const string& line) {
    vector<string> out; string field; bool quoted = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '"') {
            if (quoted && i + 1 < line.size() && line[i+1] == '"') { field += '"'; ++i; }
            else quoted = !quoted;
        } else if (c == ';' && !quoted) { out.push_back(field); field.clear(); }
        else if (c != '\r') field += c;
    }
    if (quoted) throw runtime_error("Niezamkniety cudzyslow CSV");
    out.push_back(field); return out;
}
string quote(const string& s) { string r="\""; for(char c:s) { if(c=='"') r+='"'; r+=c; } return r+'"'; }
i64 money(const string& s) {
    size_t pos = s.find('.'); string z = s.substr(0,pos), gr = pos == string::npos ? "" : s.substr(pos+1);
    if(z.empty() || !all_of(z.begin(),z.end(),::isdigit) || gr.size()>2 || !all_of(gr.begin(),gr.end(),::isdigit)) throw runtime_error("Nieprawidlowa kwota: " + s);
    while(gr.size()<2) gr+='0';
    return stoll(z)*100+stoll(gr);
}
string pln(i64 v) { ostringstream o; o << v/100 << '.'; if(v%100<10) o << '0'; o << v%100; return o.str(); }
ifstream input(const string& path) { ifstream in(path); if(!in) throw runtime_error("Nie mozna otworzyc: " + path); return in; }
vector<vector<string>> read_csv(const string& path) {
    auto in=input(path); string line; vector<vector<string>> rows;
    if(!getline(in,line)) throw runtime_error("Pusty plik: "+path);
    while(getline(in,line)) { if(!line.empty() && line!="\r") rows.push_back(fields(line)); }
    return rows;
}
Result finalize(const vector<Project>& p, vector<int> indices) {
    Result r; r.selected=move(indices); sort(r.selected.begin(), r.selected.end());
    for(int i:r.selected) {r.cost+=p[i].cost; r.score+=p[i].score;}
    return r;
}
Result city_result(const vector<Project>& p) { vector<int> a; for(int i=0;i<(int)p.size();++i) if(p[i].city) a.push_back(i); return finalize(p,move(a)); }
Result greedy(const vector<Project>& p, i64 budget) {
    auto start=chrono::steady_clock::now(); vector<int> order(p.size()), a; iota(order.begin(),order.end(),0);
    stable_sort(order.begin(),order.end(),[&](int a,int b){return p[a].score>p[b].score;});
    i64 cost=0; for(int i:order) if(p[i].cost<=budget-cost) {cost+=p[i].cost; a.push_back(i);}
    auto r=finalize(p,move(a)); r.ms=chrono::duration<double,milli>(chrono::steady_clock::now()-start).count(); return r;
}
// One bit per item/state records decisions in the previous-item layer.
struct Decisions {
    size_t states, bytes; vector<uint8_t> bits;
    Decisions(size_t items,size_t count):states(count),bytes((count+7)/8),bits(items*bytes,0) {}
    void set(size_t i,size_t j) { bits[i*bytes+j/8] |= uint8_t(1u<<(j%8)); }
    bool get(size_t i,size_t j) const {return bits[i*bytes+j/8] & uint8_t(1u<<(j%8));}
};
Result dp_budget(const vector<Project>& p, i64 budget) {
    auto start=chrono::steady_clock::now(); int B=int(budget/100); vector<int> dp(size_t(B)+1,0); Decisions take(p.size(),size_t(B)+1);
    for(size_t i=0;i<p.size();++i) {
        i64 c64=(p[i].cost+99)/100; if(c64>B || p[i].score==0) continue; int c=int(c64);
        for(int b=B;b>=c;--b) { int value=dp[b-c]+p[i].score; if(value>dp[b]) {dp[b]=value;take.set(i,b);} }
    }
    int b=B; vector<int> a;
    for(int i=int(p.size())-1;i>=0;--i) if(take.get(i,b)) {a.push_back(i); b-=int((p[i].cost+99)/100);}
    auto r=finalize(p,move(a)); if(r.cost>budget || r.score!=dp[B]) throw runtime_error("Niepoprawna rekonstrukcja DP budzetu");
    r.ms=chrono::duration<double,milli>(chrono::steady_clock::now()-start).count();return r;
}
Result dp_score(const vector<Project>& p, i64 budget) {
    auto start=chrono::steady_clock::now(); int S=0; for(auto& x:p) S+=x.score;
    const i64 INF=numeric_limits<i64>::max()/4; vector<i64> dp(size_t(S)+1,INF); dp[0]=0; Decisions take(p.size(),size_t(S)+1);
    int max_s=0;
    for(size_t i=0;i<p.size();++i) {
        int v=p[i].score; if(v==0) continue; max_s+=v;
        for(int s=max_s;s>=v;--s) if(dp[s-v]!=INF && dp[s-v]+p[i].cost<dp[s]) {dp[s]=dp[s-v]+p[i].cost;take.set(i,s);}
    }
    int best=S; while(best>0 && dp[best]>budget) --best;
    int s=best; vector<int> a;
    for(int i=int(p.size())-1;i>=0;--i) if(take.get(i,s)) {a.push_back(i);s-=p[i].score;}
    auto r=finalize(p,move(a)); if(r.cost>budget || r.score!=best || r.cost!=dp[best]) throw runtime_error("Niepoprawna rekonstrukcja DP punktow");
    r.ms=chrono::duration<double,milli>(chrono::steady_clock::now()-start).count();return r;
}
void selftest() {
    mt19937 gen(2026);
    for(int t=0;t<200;t++) {
        int n=1+gen()%11; i64 B=(1+gen()%50)*100; vector<Project> p;
        for(int i=0;i<n;++i) p.push_back({to_string(i),"",i64(1+gen()%30)*100,int(gen()%50),false});
        int optimum=0; for(int mask=0;mask<(1<<n);++mask) {i64 cost=0;int score=0;for(int i=0;i<n;++i) if(mask&(1<<i)){cost+=p[i].cost;score+=p[i].score;} if(cost<=B) optimum=max(optimum,score);}
        if(dp_score(p,B).score!=optimum || dp_budget(p,B).score!=optimum) throw runtime_error("Test brute force nieudany");
    }
    vector<Project> fractional={{"a","",101,5,false},{"b","",199,6,false}};
    if(dp_score(fractional,300).score!=11 || dp_budget(fractional,300).score!=6) throw runtime_error("Test groszy nieudany");
    cerr << "OK: 200 przypadkow brute force i zaokraglanie groszy\n";
}
int main(int argc,char** argv) try {
    if(argc==2 && string(argv[1])=="--test") {selftest();return 0;}
    if(argc!=1) throw runtime_error("Uzycie: ./bo [--test]; uruchom z katalogu repozytorium");
    auto budgets=read_csv("data/budzety.csv"); auto corrections=read_csv("data/korekty_kosztow.csv");
    unordered_map<string,pair<i64,i64>> fixes; for(auto& r:corrections) {if(r.size()!=3 || !fixes.emplace(r[0],make_pair(money(r[1]),money(r[2]))).second) throw runtime_error("Bledne poprawki");}
    set<string> official; {auto f=input("city_winners.txt");string id;while(getline(f,id)) if(!id.empty()) official.insert(id);}
    filesystem::create_directories("results"); ofstream summary("results/porownanie.csv"), selection("results/projekty.csv"), times("results/czasy.csv");
    if(!summary||!selection||!times) throw runtime_error("Nie mozna zapisac wynikow");
    summary << "pula;budzet_pln;liczba_projektow;metoda;punkty;koszt_pln;pozostalo_pln;liczba_wybranych;roznica_punktow_miasto;wzrost_proc_miasto;zgodnosc_z_miastem\n";
    selection << "pula;metoda;numer_projektu;nazwa;koszt_pln;punkty\n";
    times << "pula;metoda;czas_ms\n"; times.precision(9);
    set<string> seen, used_fixes, winners_seen;
    for(auto& br:budgets) {
        if(br.size()!=2) throw runtime_error("Bledny wiersz budzetu");
        string pool=br[0]; i64 budget=money(br[1]); vector<Project> p;
        for(auto& row:read_csv("bo_krakow_2026/"+pool)) {
            if(row.size()!=5 || !seen.insert(row[0]).second || (row[4]!="tak" && row[4]!="nie")) throw runtime_error("Bledny lub powtorzony projekt w "+pool);
            i64 c=money(row[2]); auto fix=fixes.find(row[0]); if(fix!=fixes.end()) {if(c!=fix->second.first) throw runtime_error("Nieaktualna korekta "+row[0]);c=fix->second.second;used_fixes.insert(row[0]);}
            int score=stoi(row[3]); if(score<0) throw runtime_error("Ujemna punktacja"); bool city=row[4]=="tak";
            if(city != bool(official.count(row[0]))) throw runtime_error("CSV rozny od oficjalnej listy: "+row[0]);
            if(city) winners_seen.insert(row[0]);
            p.push_back({row[0],row[1],c,score,city});
        }
        auto base=city_result(p); if(base.cost>budget) throw runtime_error("Oficjalny wynik przekracza budzet: "+pool);
        auto g=greedy(p,budget), b=dp_budget(p,budget), s=dp_score(p,budget);
        if(g.cost>budget || s.score<b.score || s.score<g.score || s.score<base.score) throw runtime_error("Niespojnosc wynikow: "+pool);
        vector<pair<string,Result>> results={{"miasto",base},{"zachlanny",g},{"dp_budzet_zl",b},{"dp_punkty_grosze",s}};
        for(auto& [method,r]:results) {
            summary << pool << ';' << pln(budget) << ';' << p.size() << ';' << method << ';' << r.score << ';' << pln(r.cost) << ';' << pln(budget-r.cost) << ';' << r.selected.size() << ';' << r.score-base.score << ';';
            if(base.score) summary << 100.0*(r.score-base.score)/base.score; else summary << "";
            summary << ';' << (r.selected==base.selected?"tak":"nie") << '\n';
            for(int i:r.selected) selection << pool << ';' << method << ';' << p[i].id << ';' << quote(p[i].name) << ';' << pln(p[i].cost) << ';' << p[i].score << '\n';
            if(method!="miasto") times << pool << ';' << method << ';' << r.ms << '\n';
        }
        cout << pool << ": miasto=" << base.score << ", zachlanny=" << g.score << ", DP budzet=" << b.score << ", DP punkty=" << s.score << ", czas DP=" << s.ms << " ms\n";
    }
    if(used_fixes.size()!=fixes.size() || winners_seen!=official) throw runtime_error("Nie wszystkie poprawki lub oficjalne projekty zostaly uzyte");
    return 0;
} catch(const exception& e) {cerr << "Blad: " << e.what() << '\n';return 1;}
