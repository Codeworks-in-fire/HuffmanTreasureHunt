// ============================================================================
//  THE HUFFMAN TREASURE HUNT - starter file (C++17)
//  Pair: Denys  &  Luis
//
//  Rule: decode every clue with YOUR OWN program. No AI, no online tools,
//        no other pair's code. The final message is opened live.
//
//  Build:  g++ -std=c++17 huffman_starter.cpp -o huff
//  Run:    ./huff 1 
//
//  Log who was DRIVER (typing) for each function, e.g.  // driver: Aline
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ---------------------------------------------------------------- given ----
// Stage key: run this on your answer and show the number to your teacher.


const ll MOD = 1000000007LL;
ll checksum(const string& s) {
    ll h = 0;
    for (unsigned char b : s) h = (h * 131 + b) % MOD;
    return h;
}
// Splits a clue .txt file into its parts. A line starting with "# Part" starts
// a new part; other "#" lines are skipped. parts[0] = Part A, parts[1] = Part B ...
string readFile(const string& path) {
    ifstream in(path, ios::binary);
    if (!in) { cerr << "Cannot open " << path << "\n"; exit(1); }
    return string((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
}

// Splits a clue .txt file into its parts. A line starting with "# Part" starts
// a new part; other "#" lines are skipped. parts[0] = Part A, parts[1] = Part B ...
vector<string> partsOf(const string& path) {
    istringstream in(readFile(path)); string line; vector<string> parts;
    while (getline(in, line)) {
        if (!line.empty() && line[0] == '#') {
            if (line.find("Part") != string::npos) parts.push_back("");
            continue;
        }
        if (parts.empty()) parts.push_back("");
        parts.back() += line + "\n";
    }
    return parts;
}

// binary tree
struct Bintree {
    int ident;
    ll freq;
    Bintree* c0;
    Bintree* c1;
    Bintree(int value, int frequ) {
        ident = value;
        freq = frequ;
        c0 = nullptr;
        c1 = nullptr;
    }
    Bintree(int value, Bintree* left, Bintree* right,int frequ) {
        ident = value;
        freq = frequ;
        c0 = left;
        c1 = right;
    }

};

struct Compare {
    bool operator()(const Bintree* a, const Bintree* b) const {
        // Use '>' for a min-heap (smallest priority value goes to the top)
        if (a -> freq != b -> freq) {
            return a -> freq > b -> freq;
        }
        return a -> ident  > b -> ident;
    }
};

void  PreOrder(Bintree* root,string & s,vector<pair<int,uint32_t>> & Decode){
    if(root== nullptr){
        return ;
    }
    if(root->ident>= Decode.size()){
        s+= '0';

    }
    else{
        s+='1';
        s+= bitset<8>(Decode[root->ident].first).to_string();
    }
    PreOrder(root->c0,s,Decode);
    PreOrder(root->c1,s,Decode);
    
    
}

void byte4_to_freq(const string& s, int it, uint32_t& ans) {
    it  = 5*it;
    ans = 0;
    uint8_t b = 0;
    for (int  k = 1; k < 5; k ++) {
        b = s[it + k];
        ans = (ans << 8) | b;
    }
}

array<char, 4> packFreqByte(uint32_t value) {
    return {
        static_cast<char>((value >> 24) & 0xFF),
        static_cast<char>((value >> 16) & 0xFF),
        static_cast<char>((value >> 8)  & 0xFF),
        static_cast<char>( value        & 0xFF)
    };
}

Bintree* fromStr(string s, int& d){
  

    if ( d >= s.size()){return nullptr ;}
    Bintree* child= new Bintree(-1,0); 
    
    if(s[d]=='0'){
        child->ident = 257;
        d+= 1; 
        child->c0 = fromStr(s,d);
        child->c1= fromStr(s,d);

    }
    else{
        d++;
        string t = s.substr(d,8);
        d += 8;
        child->ident = stoi(t,nullptr,2);

    }
    return child ; 


}

// Keeps only the '0' and '1' characters (removes line breaks).
string onlyBits(const string& s) { string b; for (char c : s) if (c == '0' || c == '1') b += c; return b; }
 
Bintree* getTree(const string& table, vector<pair<int,uint32_t>>& inputs) {
    int id= 0;
    int t1,t2,i = 0,cap;
    string temp;
    Bintree* curr = new Bintree(-1,-1);
    Bintree* curr2 = curr;
    Bintree* root = curr;
    priority_queue<Bintree*,vector<Bintree*> , Compare> smallest_tracker ; // freq then id
    // inputs are categorised as ascii value and freq
    string t = table;
    cap = t.size();
    while(i < cap) {
        temp = "";
        while (i < cap && t[i] != ' ') {
            temp.push_back(t[i]);
            i ++;
        }
        i ++;
        t2 = stoi(temp);
        temp = "";
        while(i < cap && t[i] != '\n') {
            temp.push_back(t[i]);
            i ++;
        }
        i++;
        t1 = stoi(temp);
        inputs.push_back({t2,t1}); 
    }
    sort(inputs.begin(),inputs.end(),[](const pair<int,uint32_t>& a, const pair<int,uint32_t>& b) {
        return a.first < b.first; // Use '>' for descending order
    });
    id = inputs.size();
    for (int j = 0; j < inputs.size(); j ++) {
        curr = new Bintree(j,inputs[j].second);
        smallest_tracker.push(curr);
    }
    while(smallest_tracker.size() > 1) {
        curr = smallest_tracker.top();
        smallest_tracker.pop();
        curr2 = smallest_tracker.top();
        smallest_tracker.pop();
        root = new Bintree(id,curr,curr2, curr -> freq + curr2 -> freq);
        smallest_tracker.push(root);
        id ++;
    }
    return root;
}

Bintree*  getTree( vector<pair<int,uint32_t>>& inputs) {
    int id= 0;
    int t1,t2,i = 0,cap;
    string temp;
    Bintree* curr = new Bintree(-1,-1);
    Bintree* curr2 = curr;
    Bintree* root = curr;
    priority_queue<Bintree*,vector<Bintree*> , Compare> smallest_tracker ; // freq then id
    // inputs are categorised as ascii value and freq
   
    sort(inputs.begin(),inputs.end(),[](const pair<int,uint32_t>& a, const pair<int,uint32_t>& b) {
        return a.first < b.first; // Use '>' for descending order
    });
    id = inputs.size();
    for (int j = 0; j < inputs.size(); j ++) {
        curr = new Bintree(j,inputs[j].second);
        smallest_tracker.push(curr);
    }
    while(smallest_tracker.size() > 1) {
        curr = smallest_tracker.top();
        smallest_tracker.pop();
        curr2 = smallest_tracker.top();
        smallest_tracker.pop();
        root = new Bintree(id,curr,curr2, curr -> freq + curr2 -> freq);
        smallest_tracker.push(root);
        id ++;
    }
    return root;
}

string decode( Bintree*  head,const string& message, vector<pair<int,uint32_t>>& Decodes ) {
    Bintree* curr = head;
    string m1 = "";
    int cap = Decodes.size();

    for(const char& d : message ) {
        if (d == '1') {
            curr = curr -> c1;
        } else {
            curr = curr -> c0;
        }
        if (curr -> ident < cap) {
            m1.push_back((char) (Decodes[curr -> ident].first));
            curr = head;
        }
    }
    return m1;
}

string decode( Bintree*  head,const string& message ) {
    Bintree* curr = head;
    string m1 = "";

    for(const char& d : message ) {
        if (d == '\n') {
            continue;
        }
        if (d == '1') {
            curr = curr -> c1;
        } else {
            curr = curr -> c0;
        }
        if (curr -> ident < 257) {
            m1.push_back((char) curr -> ident);
            curr = head;
        }
    }
    return m1;
}

void createTable(const string& s, vector<pair<int,uint32_t>>& Table) {
    vector<int> freq(256,0);
    for(unsigned char i : s){
        freq[static_cast<int>(i)]+=1;
    }
    for(int i =0 ;i< 256;i++){
        if(freq[i]){
            Table.push_back({ i, freq[i]});

        }
    }
   
}

    
void getCodesTree(unordered_map<char,string>& Codes, Bintree* root, vector<pair<int,uint32_t>>& inputs) {
    string temp = "";
    stack<Bintree*> hist;
    Bintree* curr = root;
    Bintree* curr2 = curr;
    bool found = true;
    while (found) {
        if(curr -> c0 != nullptr) {
            hist.push(curr);
            curr = curr-> c0;
            temp.push_back('0');
        } else if (curr -> c1  != nullptr) {
            hist.push(curr);
            curr = curr-> c1;
            temp.push_back('1');
        } else {
            Codes[(char) (inputs[curr -> ident].first)] = temp;
            curr2 = curr;
            while(curr-> c1 == nullptr || curr -> c1 == curr2 ) {
                if (curr == root) {
                    found = false;
                    break;
                }
                temp.pop_back();
                curr2 = curr;
                curr = hist.top();
                hist.pop();
            }
            if (!found) {return;}
            
            hist.push(curr);
            curr = curr -> c1;
            temp.push_back('1');
                
            
        }
    }
}

string bytePacking(const string& input) {
    string s = "";
    string temp;
    int i = 0;
    while(i+7 < input.size()) {
        s += static_cast<char>(stoi(input.substr(i,8), nullptr, 2));
        i += 8;
    }
    
    temp = input.substr(i);
    while(temp.size() < 8) {
        temp += '0';
    }
    s += static_cast<char> (stoi(temp,nullptr,2));
    return s; 
}

string readMessage(string path) {
    ifstream file(path,ios::binary);
    string s((istreambuf_iterator<char>(file)),
    istreambuf_iterator<char>());
    vector<pair<int,uint32_t>> Codes;
    int i = 1;
    int cap = s[4];  
    while(i <= cap) {
        Codes.push_back(pair<int,uint32_t> {0,0});
        Codes[i - 1].first = s[5*i];
        byte4_to_freq(s,i,Codes[i - 1].second);
        i++; 
    }

    i = 5*i;
    string message;
    Bintree* root = getTree(Codes);
    cap = s.size();
    while(i < cap ) {
        for(int j = 0; j < 8; j ++) {
            message.push_back(static_cast<char>('0' + ((s[i] >> (7 - j)) & 1)));
        }
        i ++;
    }

    string ans = decode(root,message,Codes);


    return ans;  



}


// ------------------------------------------------------------ your code ----
// Design is YOUR decision. For each step, decide which data structures and
// helper functions you need, write them above, and return the step's answer
// (see "Your answer" in the handout). Reuse your earlier helpers - later steps
// are built from earlier ones. Be ready to explain WHY you chose each structure.
//driver: Denys
string solveStep1()  {
 
    vector<int> freq(256,0);
    string s = readFile("s1_text.txt");
    string out ="";
    for(unsigned char i : s){
        freq[static_cast<int>(i)]+=1;
    }
    set<vector<int>,greater<vector<int>>> most_freq;
    for(int i =0 ;i< 256;i++){
        if(freq[i]){
            most_freq.insert({freq[i],256-i});

        }
    }
    while(!most_freq.empty()){
        vector<int> a = *most_freq.begin();
        most_freq.erase(most_freq.begin());
        out += char(256-a[1]);
    }
    return out ;


    

    



  

    

     /* s1_text.txt
                 */  
  
   
   
   
   
   
   
                }
// driver: Luis
string solveStep2()  {
    /* s2_table.txt */
    vector<string> Step2_part = partsOf("s2_table.txt");
    unordered_map<string,char> decode;
    int i =0, temp,cap = Step2_part[0].size();
    string sbin;
    string larp = "";
    while (i < cap) {
        temp = 0;
        sbin = "";
        while (i < cap && Step2_part[0][i]!=' ') {
            sbin.push_back(Step2_part[0][i]);
            i++;
        }
        temp = stoi(sbin);
        sbin = "";
        i ++;
        while(i < cap && Step2_part[0][i]!='\n' ) {
            sbin.push_back(Step2_part[0][i]);
            i ++;
        }
        decode.insert({sbin,temp});
        i ++;
    }
    auto it = decode.begin();
    sbin = "";
    cap = Step2_part[1].size(), i = 0;
    while( i < cap){
        if(Step2_part[1][i] == '\n') {
            i++;
            continue;
        }
        larp.push_back(Step2_part[1][i]);
        it = decode.find(larp);
        if(it != decode.end()) {
            sbin.push_back(decode[larp]);
            larp = "";
        }
        i ++;
    }
    return sbin; 
}

// driver: Luis
string solveStep3()  { /* clue1_codebook.txt     */
    vector<string> Step2_part = partsOf("clue1_codebook.txt");
    unordered_map<string,char> decode;
    int i =0, temp,cap = Step2_part[0].size();
    string sbin;
    string larp = "";
    while (i < cap) {
        temp = 0;
        sbin = "";
        while (i < cap && Step2_part[0][i]!=' ') {
            sbin.push_back(Step2_part[0][i]);
            i++;
        }
        temp = stoi(sbin);
        sbin = "";
        i ++;
        while(i < cap && Step2_part[0][i]!='\n' ) {
            sbin.push_back(Step2_part[0][i]);
            i ++;
        }
        decode.insert({sbin,temp});
        i ++;
    }
    auto it = decode.begin();
    sbin = "";
    cap = Step2_part[1].size(), i = 0;
    while( i < cap){
        if (Step2_part[1][i] == '\n') {
            i ++;
            continue;
        }
        larp.push_back(Step2_part[1][i]);
        it = decode.find(larp);
        if(it != decode.end()) {
            sbin.push_back(it -> second);
            larp = "";
        }
        i ++;
    }
    return sbin; 
}
//Driver: Denys
string solveStep4()  { 
    ifstream file("s4_queue.txt");
    int num ;
    char letter;
    priority_queue<pair<int,char>,vector<pair<int,char>> , greater<pair<int,char>>> smallest_tracker ;
    string t ;
    getline(file,t);
    while(file>>num>>letter){
        smallest_tracker.push({num,letter});


    }
    
    string s ="";
    while(!smallest_tracker.empty()){
        pair<int,char> a = smallest_tracker.top();
        smallest_tracker.pop();
        s+= a.second;

       
    }
    
    return s;



     }
//driver:Luis
string solveStep5()  { /* s5_freq.txt            */ 
    int id= 0;
    int t1,t2,i = 0,cap;
    string temp;
    Bintree* curr = new Bintree(-1,-1);
    Bintree* curr2 = curr;
    Bintree* root = curr;
    priority_queue<Bintree*,vector<Bintree*> , Compare> smallest_tracker ; // freq then id
    vector<pair<int,int>> inputs; // ascii value and freq
    string t = partsOf("s5_freq.txt")[0];
    cap = t.size();
    while(i < cap) {
        temp = "";
        while (i < cap && t[i] != ' ') {
            temp.push_back(t[i]);
            i ++;
        }
        i ++;
        t2 = stoi(temp);
        temp = "";
        while(i < cap && t[i] != '\n') {
            temp.push_back(t[i]);
            i ++;
        }
        i++;
        t1 = stoi(temp);
        inputs.push_back({t2,t1}); 
    }
    sort(inputs.begin(),inputs.end(),[](const pair<int,int>& a, const pair<int,int>& b) {
        return a.first < b.first; 
    });
    id = inputs.size();
    for (int j = 0; j < inputs.size(); j ++) {
        curr = new Bintree(j,inputs[j].second);
        smallest_tracker.push(curr);
    }
    while(smallest_tracker.size() > 1) {
        curr = smallest_tracker.top();
        smallest_tracker.pop();
        curr2 = smallest_tracker.top();
        smallest_tracker.pop();
        root = new Bintree(id,curr,curr2, curr -> freq + curr2 -> freq);
        smallest_tracker.push(root);
        id ++;
    }
    cap = inputs.size();
    // Traversal
    temp = "";
    vector<pair<char,string>> Codes;
    stack<Bintree*> hist;
    curr = root;
    bool found = true;
    while (found) {
        if(curr -> c0 != nullptr) {
            hist.push(curr);
            curr = curr-> c0;
            temp.push_back('0');
        } else if (curr -> c1  != nullptr) {
            hist.push(curr);
            curr = curr-> c1;
            temp.push_back('1');
        } else {
            Codes.push_back(pair<char,string> {(char) (inputs[curr -> ident].first),temp });
            curr2 = curr;
            while(curr-> c1 == nullptr || curr -> c1 == curr2 ) {
                if (curr == root) {
                    found = false;
                    break;
                }
                temp.pop_back();
                curr2 = curr;
                curr = hist.top();
                hist.pop();
            }
            if (found) {
                hist.push(curr);
                curr = curr -> c1;
                temp.push_back('1');
                
            }
        }
    }
    temp = "";
    sort(Codes.begin(),Codes.end(),[](const pair<char,string>& a, const pair<char,string>& b) {
        return a.first < b.first; // Use '>' for descending order
    });
    for(int j = 0; j < Codes.size() ; j++ ) {
        temp += Codes[j].second;
    }

    return temp; 
}
// driver: Luis
string solveStep6()  { /* clue2_frequency_scroll.txt (in clue2.zip) */
    vector<string> t = partsOf("clue2/clue2_frequency_scroll.txt");
    vector<pair<int,uint32_t>> Decoding;
    Bintree* Tree1 = getTree(t[0],Decoding);
    t[1] = onlyBits(t[1]);
    string ans = decode(Tree1,t[1],Decoding);
    
    return ans; 
    }
//driver: Denys
string solveStep7()  { 
    vector<pair<int,uint32_t>> Decode; // ascii then frequency
    
    string t = partsOf("s7_freq.txt")[0];
    
    Bintree* root =getTree(t,Decode);

    string s = "";
    PreOrder(root,s,Decode);
    return s ;



    }
// driver: Denys
string solveStep8()  { 
    vector<string> arr = partsOf("clue3/clue3_tree_map.txt");
    int d= 0 ;
    arr[0] = onlyBits(arr[0]);
    Bintree* root = fromStr(arr[0],d);
    
    /* clue3_tree_map.txt     (in clue3.zip) */ 
    return decode(root,arr[2]); }


    // driver: Luis
string solveStep9()  { /* s9_bits.txt            */ 
    string s = "";
    string temp;
    string input = partsOf("s9_bits.txt")[0];
    input.pop_back();
    int i = 0;
    while(i+7 < input.size()) {
        s += static_cast<char>(stoi(input.substr(i,8), nullptr, 2));
        i += 8;
    }
    
    temp = input.substr(i);
    while(temp.size() < 8) {
        temp += '0';
    }
    s += static_cast<char> (stoi(temp,nullptr,2));
    return s; 
}


//driver: Luis
string solveStep10() {



    return readMessage("clue4/clue4_sealed_box.huff");  



}

//driver: Luis
string solveStep11() { /* clue5_last_lock.huff   (in clue5.zip) */ 
    



    return readMessage("clue5/clue5_last_lock.huff");  
}

string solveStep12() { 
    ofstream outFile("s12.huff", std::ios::out | std::ios::trunc);
    /* s12_input.txt -> also save your file as s12.huff */ 
    
    string t = partsOf("s12_input.txt")[0];
    vector<pair<int,uint32_t>> freq; // frequency Table
    unordered_map<char,string> Codes; // Used to code the characters into strings
    createTable(t,freq);
    Bintree* root = getTree(freq);
    
    string output = "";

    output += "HUF1";
    output+= (unsigned char) (freq.size());
    // frequency table
    array<char,4> packed;
    for (pair<int,uint32_t> pair : freq) {
        output += (unsigned char) (pair.first);
        packed = packFreqByte(pair.second);
        for (int j = 0; j < 4; j ++ ) {
            output += packed[j] ;
        }
        
    }

    // making the code
    string message = "";
    getCodesTree(Codes,root,freq);
    
    for (char c : t) {
        message += Codes[c];
    }
    

    // byte packing
    output += bytePacking(message); 
    
    outFile << output;

    outFile.close(); 

    return output; }


string solveStep13() { /* clue5_last_lock.huff   (in clue5.zip) */ 
    



    return readMessage("practice_final.huff");  
}


// ----------------------------------------------------------------- main ----
// Run:  ./huff 3     -> prints step 3's answer and
//  its stage key
int main(int argc, char** argv) {
    if (argc < 2) { cout << "Usage: ./huff <step 1-12>\n"; return 0; }
    int step = atoi(argv[1]);
    string answer;
    switch (step) {
        case 1: answer = solveStep1(); break;   case 2: answer = solveStep2(); break;
        case 3: answer = solveStep3(); break;   case 4: answer = solveStep4(); break;
        case 5: answer = solveStep5(); break;   case 6: answer = solveStep6(); break;
        case 7: answer = solveStep7(); break;   case 8: answer = solveStep8(); break;
        case 9: answer = solveStep9(); break;   case 10: answer = solveStep10(); break;
        case 11: answer = solveStep11(); break; case 12: answer = solveStep12(); break;
        case 13: answer = solveStep13(); break;
        default: cout << "Steps are 1-13\n"; return 0;
    }
    cout << "Step " << step << " answer:\n" << answer << "\n";
    cout << "Stage key: " << checksum(answer) << "  (last two digits: " << checksum(answer) % 100 << ")\n";

    //testing

    return 0;
}



/*
./huff 1
./huff 2
./huff 3
./huff 4
./huff 5
./huff 6
./huff 7
./huff 8
./huff 9
./huff 10
./huff 11
./huff 12
./huff 13
*/