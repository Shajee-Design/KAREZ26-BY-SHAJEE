#include <iostream>
#include <iomanip>
using namespace std;

const int MAXR = 25;
const int MAXC = 25;
const int MAXNR = 12;
const int MAXLINE = 101;
const long long MOD_SIG = 1000000007;
const long long MOD_WALK = 1000003;

// --- Part 0 & 1 Prototypes ---
void updateSignature(long long &S, long long x); //Updates the signature S with new value x.

void CalculateParameters(long long ID, int parameter[]); //Calculates the 13 parameters based on CMS ID and stores them in parameter[].

void displayParameters(int parameter[], long long &p0Sig); //Displays the 13 parameters and computes P0 SIGNATURE.

long long nextRandom(long long &state); //Generates the next random number based on the current state.

long long rnd(long long &state, int lo, int hi); // Generates a random number in the range [lo, hi] based on the current state.

void startPart(long long &state, long long ID, int p); // Initializes the random state for part p and performs 10 warm-up calls.

bool IsDuplicateCode(char L1[], char L2[], int num[], char C1, char C2, int cnum, int i); //Checks whether code (C1, C2, cnum) already exists in mohallas 0..i-1.

void generateMohallas(long long &state, long long ID, int parameter[], char type[],
                      int size[], long long demand[], char L1[], char L2[],
                      int num[], int LR[], int LC[], long long &D); //Generates parameter[0] mohallas in Part 1 RNG order and computes total demand D.
void displayPart1(int parameter[], char type[], int size[], long long demand[],
                  char L1[], char L2[], int num[], int LR[], int LC[],
                  long long &D, long long &P1_Signature); //Prints mohalla table, H/S/R/F totals, D, and P1 SIGNATURE.

// --- Part 2 Prototypes ---
int typeRank(char t);
bool comesBeforeA(int a, int b, const char type[], const long long demand[], int parameter[]); // Determines if mohalla a comes before mohalla b according to Policy A.
void runPolicyA(int parameter[], long long V, const char type[],
                const long long demand[], int order[], long long allocA[]); // Computes Policy A serving order[] and water allocation allocA[].

void runPolicyB(int count, long long V, long long D,
                const long long demand[], long long allocB[]); // Distributes V litres proportionally among count items using Largest Remainder.
                
void runPolicyC(int parameter[], long long V, const char type[],
                const long long demand[], long long allocC[]); // Allocates water according to Policy C: Hospitals get 100% first, remaining water is shared by Policy B among S/R/F.
void computeMeasures(int parameter[], const long long demand[], const long long alloc[],
                     int &full, int &zero, int &minPct, int &avgPct); // Computes FULL, ZERO, MIN%, and AVG% measures for a policy allocation.
void sortDemands(int parameter[], const long long demand[], long long sortedD[]); // Sorts the demand array in ascending order and stores it in sortedD[].
int binaryCountLE(int parameter[], const long long sortedD[], long long X, int &cmp); // Counts the number of demands less than or equal to X using binary search on sortedD[].
int linearCountLE(int parameter[], const long long sortedD[], long long X, int &cmp); // Counts the number of demands less than or equal to X using linear search on sortedD[].
void runPart2Searches(int parameter[], long long V, const long long demand[], long long &p2Sig); // Runs binary and linear searches for X1, X2, X3, prints results, and updates p2Sig.
void displayPart2(int parameter[], long long D, const char type[],
                  const long long demand[], long long &p2Sig); // Runs Policies A, B, C, prints Part 2 outputs, and computes P2 SIGNATURE.


 // --- Part 3 Prototypes ---
void solveTanker(int ver, int idx, int lim, int cap, const int s[], const int p[],
                 const int remP[], int curL, int curP, int curPick[],
                 int &bestP, int &bestL, int bestPick[], long long &calls); //Solves the tanker allocation problem for a given set of parameters.
void displayPart3(long long &state, long long ID, int parameter[], long long &p3Sig); //Displays the results of Part 3, including the best allocation and signature.

// --- Part 4 Prototypes ---
int myAbs(int x);
void getDir(int dir, int dr[], int dc[]);
void buildValleyMap(long long &state, long long ID, int parameter[],
                    int h[][MAXC], int cellType[][MAXC], int rain[][MAXC]); //Builds the valley map for Part 4 based on the given parameters and random state.
void findSinkMemo(int r, int c, int R, int C, int dir, const int h[][MAXC],
                  const int cellType[][MAXC], int memoR[][MAXC], int memoC[][MAXC],
                  int &sr, int &sc, long long &calls); //Finds the sink for a given cell (r, c) using memoization to avoid redundant calculations.
void findSinkNoMemo(int r, int c, int R, int C, int dir, const int h[][MAXC],
                    const int cellType[][MAXC], int &sr, int &sc, long long &calls); //Finds the sink for a given cell (r, c) without using memoization, counting the number of calls made.
void computeBasins(int R, int C, int dir, const int h[][MAXC], const int cellType[][MAXC],
                   const int rain[][MAXC], char bMap[][MAXC], int bSinkR[], int bSinkC[],
                   int bCells[], long long bWater[], int &numBasins,
                   long long &callsM, long long &callsNM); //Computes the basins in the valley map, filling in the basin map, sink coordinates, cell counts, and water allocations for each basin, while counting the number of calls made with and without memoization.
void printBasins(int R, int C, int dir, const int h[][MAXC], const int cellType[][MAXC],
                 const char bMap[][MAXC], const int bSinkR[], const int bSinkC[],
                 const int bCells[], const long long bWater[], int numBasins,
                 long long callsM, long long callsNM); //Prints the basin information, including the basin map, sink coordinates, cell counts, and water allocations for each basin, along with the number of calls made with and without memoization.
void displayPart4(long long &state, long long ID, int parameter[], int h[][MAXC],
                  int cellType[][MAXC], int rain[][MAXC], char bMap[][MAXC],
                  int bSinkR[], int bSinkC[], int bCells[], long long bWater[],
                  int &numBasins, long long &p4Sig); //Displays the results of Part 4, including the basin information and signature.
void runTestMap(int R, int C, int parameter[]); //Runs a test on the valley map generation and basin computation for a given map size and parameters, printing the results.

// --- Part 5 Prototypes ---
void matMul(int n, const long long A[][MAXNR], const long long B[][MAXNR], long long C[][MAXNR]); //Multiplies two n x n matrices A and B, storing the result in C.

void matPowerRec(int n, const long long A[][MAXNR], int k, long long P[][MAXNR], int &mults); //Computes the k-th power of an n x n matrix A recursively, storing the result in P and counting the number of multiplications performed.

long long detRec(int s, const long long m[][MAXNR], long long &calls); //Computes the determinant of an s x s matrix m recursively, counting the number of recursive calls made.

void visitRec(int u, int n, const int adj[][MAXNR], int vis[]); //Visits all reachable nodes from node u in a graph represented by an adjacency matrix adj, marking visited nodes in vis[].

void tryGroupsRec(int idx, int chosen, int n, int numPipes, const int pu[], const int pv[],
                  int adj[][MAXNR], long long &groupsChecked, long long &plansFound); //Tries all combinations of pipes to find valid groups of connected components in a graph, counting the number of groups checked and plans found.

void printPart5(int nr, int K, int numPipes, const int pu[], const int pv[],const int deg[], const long long A[][MAXNR], const long long A2[][MAXNR],const long long W1[][MAXNR], int m1, int m2, long long plans1,long long detCalls, long long plans2, long long groups); // Prints pipe list, matrix A, degrees, A^2 diagonal, W, mults, and plan counts. //Displays the results of Part 5, including the number of groups checked and plans found, along with the signature.

void runTestPipes(int n, int m); //Runs a test on the pipe network for a given number of nodes n and pipes m, printing the results of the group finding algorithm.

// --- Part 6 Prototypes ---
int strLen(const char s[]);

bool strEq(const char a[], const char b[]);

void strCopy(char dst[], const char src[]);

void toUpperStr(char s[]);

int splitWords(const char line[], char w[][MAXLINE]);

bool parseNum(const char s[], long long &val);

int findCommand(const char word[], const char cmds[][10]);

void encodeSMS(long long ID, int parameter[], const char bMap[][MAXC],
               char rpt[], int &rptLen, int &sms, long long &hash);

bool verifySMS(int parameter[], const char bMap[][MAXC], const char rpt[]);

void supplyBasin(int parameter[], char bn, long long basinWater,
                 const char mBasin[], const long long demand[],
                 long long mRecv[], long long &delivered, long long &waterLeft);

void displayPart6(long long ID, int parameter[], const char L1[], const char L2[],
                  const int num[], const int LR[], const int LC[], const long long demand[],
                  const int cellType[][MAXC], const char bMap[][MAXC], int numBasins,
                  const long long bWater[], long long &p6Sig, bool show);

void sigPart01(long long &state, long long ID, int parameter[], char type[], int size[],
               long long demand[], char L1[], char L2[], int num[], int LR[], int LC[],
               long long &D, long long &p0Sig, long long &p1Sig);

void sigPart2(int parameter[], long long D, const char type[], const long long demand[],
              long long &p2Sig);

void sigPart3(long long &state, long long ID, int parameter[], long long &p3Sig);

void sigPart4(long long &state, long long ID, int parameter[], int h[][MAXC],
              int cellType[][MAXC], int rain[][MAXC], char bMap[][MAXC], int bSinkR[],
              int bSinkC[], int bCells[], long long bWater[], int &numBasins, long long &p4Sig);

void buildPipesForSig(long long &state, long long ID, int nr, long long A[][MAXNR],
                      int pu[], int pv[], int deg[], int &numPipes);

void sigPart5(long long &state, long long ID, int parameter[], long long &p5Sig);

void findMohalla(int parameter[], const char L1[], const char L2[], const int num[],
                 const char type[], const int size[], const long long demand[],
                 const int LR[], const int LC[], const char target[]);

void runReportCmd(long long &state, long long ID, int parameter[], char type[], int size[],
                  long long demand[], char L1[], char L2[], int num[], int LR[], int LC[],
                  long long &D, int h[][MAXC], int cellType[][MAXC], int rain[][MAXC],
                  char bMap[][MAXC], int bSinkR[], int bSinkC[], int bCells[],
                  long long bWater[], int &numBasins, long long &p6Sig);

void runAllParts(long long &state, long long ID, int parameter[], char type[], int size[],
                 long long demand[], char L1[], char L2[], int num[], int LR[], int LC[],
                 long long &D, int h[][MAXC], int cellType[][MAXC], int rain[][MAXC],
                 char bMap[][MAXC], int bSinkR[], int bSinkC[], int bCells[],
                 long long bWater[], int &numBasins, long long sigs[]);

void runSignParts(long long &state, long long ID, int parameter[], char type[], int size[],
                  long long demand[], char L1[], char L2[], int num[], int LR[], int LC[],
                  long long &D, int h[][MAXC], int cellType[][MAXC], int rain[][MAXC],
                  char bMap[][MAXC], int bSinkR[], int bSinkC[], int bCells[],
                  long long bWater[], int &numBasins, long long sigs[]);

bool handleCommand(int cmd, char w[][MAXLINE], int wc, bool &hasID, long long &ID,
                   long long &state, int parameter[], char type[], int size[],
                   long long demand[], char L1[], char L2[], int num[], int LR[], int LC[],
                   long long &D, int h[][MAXC], int cellType[][MAXC], int rain[][MAXC],
                   char bMap[][MAXC], int bSinkR[], int bSinkC[], int bCells[],
                   long long bWater[], int &numBasins, long long sigs[]);
// ==================== PART 0 ====================

// Appends a non-negative integer x to signature S modulo 1000000007.
// Inputs: S (by ref), x. Output: updates S.
void updateSignature(long long &S, long long x) {
    S = (S * 31 + x) % MOD_SIG;
}

// Computes all 13 personal parameters from ID into parameter[0..12].
// Inputs: ID, parameter[]. Output: fills parameter[].
void CalculateParameters(long long ID, int parameter[]) {
    parameter[0] = 12 + ID % 7;
    parameter[1] = 40 + ID % 31;
    parameter[2] = ID % 2;
    parameter[3] = 10 + ID % 6;
    parameter[4] = 12000 + 500 * (ID % 13);
    parameter[5] = 12 + ID % 5;
    parameter[6] = 16 + (ID / 10) % 7;
    parameter[7] = 5 + (ID / 100) % 3;
    parameter[8] = ID % 8;
    parameter[9] = 2 + (ID / 1000) % 3;
    parameter[10] = 3 + (ID / 10000) % 4;
    parameter[11] = 6 + (ID / 7) % 3;
    parameter[12] = 20 + ID % 11;
}

// Prints all 13 parameters and computes P0 SIGNATURE.
// Inputs: parameter[]. Output: prints Part 0 and sets p0Sig (by ref).
void displayParameters(int parameter[], long long &p0Sig) {
    cout<<"------Parameters------"<<endl;
    cout<<"No. of mohallas (N) : "<<parameter[0]<<endl;  // N
    cout<<"Percent of demand available (PCT) : "<<parameter[1]<<endl; // PCT
    cout<<"Rule inside Policy A (VAR) : "<<parameter[2]<<endl;  // VAR
    cout<<"Number of tanker requests (M) : "<<parameter[3]<<endl;  // M
    cout<<"Tanker capacity in Liters (Q) : "<<parameter[4]<<endl; // Q
    cout<<"Rows of the Map (R) : "<<parameter[5]<<endl; // R
    cout<<"Columns of the Map (C) : "<<parameter[6]<<endl;  // C
    cout<<"Smoothing rounds (SM) : "<<parameter[7]<<endl;  // SM
    cout<<"Direction Order (DIR) : "<<parameter[8]<<endl;  // DIR
    cout<<"Number of Wells (KW) : "<<parameter[9]<<endl;   // KW
    cout<<"Number of rock cells (KB) : "<<parameter[10]<<endl;  // KB
    cout<<"Number of reservoirs (NR) : "<<parameter[11]<<endl;  // NR
    cout<<"Walk Length (K) : "<<parameter[12]<<endl;  // K

    p0Sig = 0;

    for(int i = 0 ; i<13 ; i++){
        updateSignature(p0Sig,parameter[i]);
    }
    cout<<"P0 SIGNATURE = "<<p0Sig<<endl<<endl;
}

// Advances the Park-Miller LCG random state by one step.
// Input: state (by ref). Output: updated random state.
long long nextRandom(long long &state) {
    state = (state * 48271) % 2147483647;
    return state;
}

// Returns a pseudo-random number in [lo, hi] inclusive.
// Inputs: state (by ref), lo, hi. Output: random value in [lo, hi].
long long rnd(long long &state, int lo, int hi) {
    return lo + nextRandom(state) % (hi - lo + 1);
}

// Seeds state for part p and performs 10 warm-up calls.
// Inputs: state (by ref), ID, p. Output: updates state.
void startPart(long long &state, long long ID, int p) {
    state = ID * 10 + p;
    for (int i = 1; i <= 10; i++) nextRandom(state);
}

// ==================== PART 1 ====================

// Checks whether code (C1, C2, cnum) already exists in mohallas 0..i-1.
// Inputs: code arrays, candidate values, count i. Output: true if duplicate.
bool IsDuplicateCode(char L1[], char L2[], int num[], char C1, char C2, int cnum, int i) {
    for (int j = 0; j < i; j++) {
        if (L1[j] == C1 && L2[j] == C2 && num[j] == cnum) return true;
    }
    return false;
}

// Generates parameter[0] mohallas in Part 1 RNG order and computes total demand D.
// Inputs: state (by ref), ID, parameter[]. Outputs: mohalla arrays and D (by ref).
void generateMohallas(long long &state, long long ID, int parameter[], char type[],
                      int size[], long long demand[], char L1[], char L2[],
                      int num[], int LR[], int LC[], long long &D) {
    startPart(state, ID, 1);
    D = 0;
    for (int i = 0; i < parameter[0]; i++) {
        long long t = rnd(state, 1, 100);
        int lo, hi, rate;
        if (t <= 8)       { type[i] = 'H'; lo = 50;  hi = 400;  rate = 120; }
        else if (t <= 20) { type[i] = 'S'; lo = 200; hi = 1500; rate = 20; }
        else if (t <= 40) { type[i] = 'F'; lo = 5;   hi = 60;   rate = 3000; }
        else              { type[i] = 'R'; lo = 300; hi = 6000; rate = 75; }
        size[i] = (int)rnd(state, lo, hi);
        char C1, C2; int cnum;
        do {
            C1 = 'A' + (int)rnd(state, 0, 25);
            C2 = 'A' + (int)rnd(state, 0, 25);
            cnum = (int)rnd(state, 100, 999);
        } while (IsDuplicateCode(L1, L2, num, C1, C2, cnum, i));
        L1[i] = C1; L2[i] = C2; num[i] = cnum;
        LR[i] = (int)rnd(state, 0, 99);
        LC[i] = (int)rnd(state, 0, 99);
        demand[i] = (long long)size[i] * rate;
        D += demand[i];
    }
}

// Prints mohalla table, H/S/R/F totals, D, and P1 SIGNATURE.
// Inputs: parameter[], mohalla arrays, D. Output: sets P1_Signature (by ref).
void displayPart1(int parameter[], char type[], int size[], long long demand[],
                  char L1[], char L2[], int num[], int LR[], int LC[],
                  long long &D, long long &P1_Signature) {
    P1_Signature = 0;
    for (int i = 0; i < parameter[0]; i++) {
        cout << (i + 1) << ". " << L1[i] << L2[i] << "-" << num[i] << " " << type[i]
             << " " << size[i] << " " << demand[i] << " (" << LR[i] << "," << LC[i] << ")\n";
        int tNum = (type[i] == 'H') ? 1 : (type[i] == 'S') ? 2 : (type[i] == 'R') ? 3 : 4;
        updateSignature(P1_Signature, tNum); updateSignature(P1_Signature, size[i]);
        updateSignature(P1_Signature, (int)L1[i]); updateSignature(P1_Signature, (int)L2[i]);
        updateSignature(P1_Signature, (int)'-');
        updateSignature(P1_Signature, '0' + (num[i] / 100));
        updateSignature(P1_Signature, '0' + (num[i] / 10) % 10);
        updateSignature(P1_Signature, '0' + (num[i] % 10));
        updateSignature(P1_Signature, LR[i]); updateSignature(P1_Signature, LC[i]);
        updateSignature(P1_Signature, demand[i]);
    }
    updateSignature(P1_Signature, D);
    char OrderofEach[4] = {'H', 'S', 'R', 'F'};
    for (int j = 0; j < 4; j++) {
        long long sum = 0; int count = 0;
        for (int k = 0; k < parameter[0]; k++) {
            if (type[k] == OrderofEach[j]) { sum += demand[k]; count++; }
        }
        cout << OrderofEach[j] << ": " << count << " mohallas, demand = " << sum << "\n";
    }
    cout << "Total Demand D = " << D << "\nP1 SIGNATURE = " << P1_Signature << "\n\n";
}

// ==================== PART 2 ====================

// Maps mohalla type letter to Policy A rank (H=1, S=2, R=3, F=4).
// Input: type letter t. Output: rank 1..4.
int typeRank(char t) {
    if (t == 'H') return 1;
    if (t == 'S') return 2;
    if (t == 'R') return 3;
    return 4;
}

// Returns true if mohalla a comes before mohalla b under Policy A rules.
// Inputs: a, b, type[], demand[], parameter[]. Output: bool.
bool comesBeforeA(int a, int b, const char type[], const long long demand[], int parameter[]) {
    int rankA = typeRank(type[a]), rankB = typeRank(type[b]);
    if (rankA != rankB) return rankA < rankB;
    if (demand[a] != demand[b]) {
        if (parameter[2] == 0) return demand[a] < demand[b];
        return demand[a] > demand[b];
    }
    return a < b;
}

// Computes Policy A serving order[] and water allocation allocA[].
// Inputs: parameter[], V, type[], demand[]. Outputs: order[], allocA[].
void runPolicyA(int parameter[], long long V, const char type[],
                const long long demand[], int order[], long long allocA[]) {
    for (int i = 0; i < parameter[0]; i++) order[i] = i;
    for (int i = 0; i < parameter[0] - 1; i++) {
        for (int j = 0; j < parameter[0] - 1 - i; j++) {
            if (comesBeforeA(order[j + 1], order[j], type, demand, parameter)) {
                int temp = order[j]; order[j] = order[j + 1]; order[j + 1] = temp;
            }
        }
    }
    long long remainingV = V;
    for (int i = 0; i < parameter[0]; i++) {
        int idx = order[i];
        if (remainingV >= demand[idx]) { allocA[idx] = demand[idx]; remainingV -= demand[idx]; }
        else { allocA[idx] = remainingV; remainingV = 0; }
    }
}

// Distributes V litres proportionally among count items using Largest Remainder.
// Inputs: count, V, D, demand[]. Output: fills allocB[].
void runPolicyB(int count, long long V, long long D,
                const long long demand[], long long allocB[]) {
    long long rem[20], sumBase = 0;
    int idx[20];
    for (int i = 0; i < count; i++) {
        allocB[i] = (D > 0) ? (V * demand[i]) / D : 0;
        rem[i] = (D > 0) ? (V * demand[i]) % D : 0;
        sumBase += allocB[i]; idx[i] = i;
    }
    long long left = V - sumBase;
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            int a = idx[j], b = idx[j + 1];
            if (rem[b] > rem[a] || (rem[b] == rem[a] && b < a)) { idx[j] = b; idx[j + 1] = a; }
        }
    }
    for (int i = 0; i < left; i++) allocB[idx[i]] += 1;
}

// Policy C: Hospitals get 100% first; remaining water uses Policy B on S/R/F.
// Inputs: parameter[], V, type[], demand[]. Output: fills allocC[].
void runPolicyC(int parameter[], long long V, const char type[],
                const long long demand[], long long allocC[]) {
    long long remV = V, otherD = 0, subD[20], subA[20];
    int mapIdx[20], cnt = 0;
    for (int i = 0; i < parameter[0]; i++) {
        if (type[i] == 'H') {
            long long give = (remV >= demand[i]) ? demand[i] : remV;
            allocC[i] = give; remV -= give;
        } else {
            allocC[i] = 0; subD[cnt] = demand[i]; mapIdx[cnt++] = i; otherD += demand[i];
        }
    }
    if (cnt > 0 && otherD > 0 && remV > 0) {
        runPolicyB(cnt, remV, otherD, subD, subA);
        for (int i = 0; i < cnt; i++) allocC[mapIdx[i]] = subA[i];
    }
}

// Computes FULL, ZERO, MIN%, and AVG% for one policy's allocations.
// Inputs: parameter[], demand[], alloc[]. Outputs: full, zero, minPct, avgPct (by ref).
void computeMeasures(int parameter[], const long long demand[], const long long alloc[],
                     int &full, int &zero, int &minPct, int &avgPct) {
    full = 0; zero = 0; minPct = 100;
    long long sumPct = 0;
    for (int i = 0; i < parameter[0]; i++) {
        if (alloc[i] == demand[i]) full++;
        if (alloc[i] == 0) zero++;
        int pct = (int)((alloc[i] * 100) / demand[i]);
        if (pct < minPct) minPct = pct;
        sumPct += pct;
    }
    avgPct = (int)(sumPct / parameter[0]);
}

// Copies demand[] into sortedD[] and sorts ascending.
// Inputs: parameter[], demand[]. Output: sortedD[].
void sortDemands(int parameter[], const long long demand[], long long sortedD[]) {
    for (int i = 0; i < parameter[0]; i++) sortedD[i] = demand[i];
    for (int i = 0; i < parameter[0] - 1; i++) {
        for (int j = 0; j < parameter[0] - 1 - i; j++) {
            if (sortedD[j] > sortedD[j + 1]) {
                long long temp = sortedD[j]; sortedD[j] = sortedD[j + 1]; sortedD[j + 1] = temp;
            }
        }
    }
}

// Counts demands <= X using binary search and counts comparisons.
// Inputs: parameter[], sortedD[], X. Output: count <= X and cmp (by ref).
int binaryCountLE(int parameter[], const long long sortedD[], long long X, int &cmp) {
    cmp = 0;
    int lo = 0, hi = parameter[0];
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        cmp++;
        if (sortedD[mid] <= X) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

// Counts demands <= X using linear search and counts comparisons.
// Inputs: parameter[], sortedD[], X. Output: count <= X and cmp (by ref).
int linearCountLE(int parameter[], const long long sortedD[], long long X, int &cmp) {
    cmp = 0;
    int pos = 0;
    while (pos < parameter[0]) {
        cmp++;
        if (sortedD[pos] > X) break;
        pos = pos + 1;
    }
    return pos;
}

// Runs binary and linear searches for X1, X2, X3 and updates p2Sig.
// Inputs: parameter[], V, demand[], p2Sig (by ref). Output: prints search counts.
void runPart2Searches(int parameter[], long long V, const long long demand[], long long &p2Sig) {
    long long sortedD[20], X[3] = {V / parameter[0], 50000, 250000};
    sortDemands(parameter, demand, sortedD);
    for (int k = 0; k < 3; k++) {
        int bCmp = 0, lCmp = 0;
        int bAns = binaryCountLE(parameter, sortedD, X[k], bCmp);
        int lAns = linearCountLE(parameter, sortedD, X[k], lCmp);
        cout << "X = " << X[k] << ": binary ans=" << bAns << " (cmp=" << bCmp
             << "), linear ans=" << lAns << " (cmp=" << lCmp << ")\n";
        updateSignature(p2Sig, X[k]); updateSignature(p2Sig, bAns);
        updateSignature(p2Sig, bCmp); updateSignature(p2Sig, lCmp);
    }
}

// Runs Policies A, B, C, prints Part 2 output, and computes P2 SIGNATURE.
// Inputs: parameter[], D, type[], demand[]. Output: sets p2Sig (by ref).
void displayPart2(int parameter[], long long D, const char type[],
                  const long long demand[], long long &p2Sig) {
    long long V = (D * parameter[1]) / 100, allocA[20], allocB[20], allocC[20];
    int order[20];
    runPolicyA(parameter, V, type, demand, order, allocA);
    runPolicyB(parameter[0], V, D, demand, allocB);
    runPolicyC(parameter, V, type, demand, allocC);
    cout << "\n--- Part 2: Sharing the Water ---\nV = " << V << "\nPolicy A order:";
    for (int i = 0; i < parameter[0]; i++) cout << " " << (order[i] + 1);
    cout << "\n#   Demand    PolicyA   PolicyB   PolicyC\n";
    for (int i = 0; i < parameter[0]; i++) {
        cout << (i + 1) << "   " << demand[i] << "   " << allocA[i]
             << "   " << allocB[i] << "   " << allocC[i] << "\n";
    }
    int fA, zA, mA, aA, fB, zB, mB, aB, fC, zC, mC, aC;
    computeMeasures(parameter, demand, allocA, fA, zA, mA, aA);
    computeMeasures(parameter, demand, allocB, fB, zB, mB, aB);
    computeMeasures(parameter, demand, allocC, fC, zC, mC, aC);
    cout << "A: FULL " << fA << ", ZERO " << zA << ", MIN% " << mA << ", AVG% " << aA << "\n";
    cout << "B: FULL " << fB << ", ZERO " << zB << ", MIN% " << mB << ", AVG% " << aB << "\n";
    cout << "C: FULL " << fC << ", ZERO " << zC << ", MIN% " << mC << ", AVG% " << aC << "\n";
    p2Sig = 0; updateSignature(p2Sig, V);
    for (int i = 0; i < parameter[0]; i++) updateSignature(p2Sig, allocA[i]);
    for (int i = 0; i < parameter[0]; i++) updateSignature(p2Sig, allocB[i]);
    updateSignature(p2Sig, fA); updateSignature(p2Sig, zA); updateSignature(p2Sig, mA); updateSignature(p2Sig, aA);
    updateSignature(p2Sig, fB); updateSignature(p2Sig, zB); updateSignature(p2Sig, mB); updateSignature(p2Sig, aB);
    runPart2Searches(parameter, V, demand, p2Sig);
    cout << "P2 SIGNATURE = " << p2Sig << "\n\n";
}

// ==================== PART 3 ====================

// Recursive tanker loader for Versions 1, 2, and 3 (TAKE first, then SKIP).
// Inputs: ver (1/2/3), idx, lim, cap, s[], p[], remP[], curL, curP, curPick[]. Outputs: bestP, bestL, bestPick[], calls.
void solveTanker(int ver, int idx, int lim, int cap, const int s[], const int p[],
                 const int remP[], int curL, int curP, int curPick[],
                 int &bestP, int &bestL, int bestPick[], long long &calls) {
    calls++;
    if (ver == 3 && curP + remP[idx] < bestP) return;
    if (idx == lim) {
        if (curL <= cap && (curP > bestP || (curP == bestP && curL < bestL))) {
            bestP = curP; bestL = curL;
            for (int i = 0; i < lim; i++) bestPick[i] = curPick[i];
        }
        return;
    }
    if (ver == 1 || curL + s[idx] <= cap) {
        curPick[idx] = 1;
        solveTanker(ver, idx + 1, lim, cap, s, p, remP, curL + s[idx], curP + p[idx],
                    curPick, bestP, bestL, bestPick, calls);
    }
    curPick[idx] = 0;
    solveTanker(ver, idx + 1, lim, cap, s, p, remP, curL, curP,
                curPick, bestP, bestL, bestPick, calls);
}

// Generates M requests, runs tanker Versions 1-3 + small test, and computes P3 SIGNATURE.
// Inputs: state (by ref), ID, parameter[]. Output: prints Part 3 and sets p3Sig (by ref).
void displayPart3(long long &state, long long ID, int parameter[], long long &p3Sig) {
    int s[20], pr[20], remP[21], cur[20], pk1[20], pk2[20], pk3[20], pk4[20];
    startPart(state, ID, 3);
    for (int j = 0; j < parameter[3]; j++) {
        s[j] = (int)rnd(state, 10, 90) * 100;
        pr[j] = (int)rnd(state, 1, 9);
        pk1[j] = 0; pk2[j] = 0; pk3[j] = 0;
    }
    remP[parameter[3]] = 0;
    for (int i = parameter[3] - 1; i >= 0; i--) remP[i] = remP[i + 1] + pr[i];
    int bP1 = 0, bL1 = 0, bP2 = 0, bL2 = 0, bP3 = 0, bL3 = 0, bP4 = 0, bL4 = 0;
    long long c1 = 0, c2 = 0, c3 = 0, c4 = 0;
    solveTanker(1, 0, parameter[3], parameter[4], s, pr, remP, 0, 0, cur, bP1, bL1, pk1, c1);
    solveTanker(2, 0, parameter[3], parameter[4], s, pr, remP, 0, 0, cur, bP2, bL2, pk2, c2);
    solveTanker(3, 0, parameter[3], parameter[4], s, pr, remP, 0, 0, cur, bP3, bL3, pk3, c3);
    int Q4 = (s[0] + s[1] + s[2] + s[3]) / 2;
    for (int i = 0; i < 4; i++) pk4[i] = 0;
    solveTanker(2, 0, 4, Q4, s, pr, remP, 0, 0, cur, bP4, bL4, pk4, c4);
    cout << "--- Part 3: The Emergency Tanker ---\n";
    for (int i = 0; i < parameter[3]; i++) cout << "Request " << (i + 1) << ": " << s[i] << " L, priority " << pr[i] << "\n";
    cout << "Best group:"; for (int i = 0; i < parameter[3]; i++) if (pk1[i]) cout << " " << (i + 1);
    cout << " (" << bL1 << " L, priority " << bP1 << ")\nCalls: V1=" << c1 << ", V2=" << c2 << ", V3=" << c3 << "\n";
    bool same = true;
    for (int i = 0; i < parameter[3]; i++) if (pk1[i] != pk2[i] || pk1[i] != pk3[i]) same = false;
    cout << "SAME ANSWER IN ALL VERSIONS: " << (same ? "YES" : "NO") << "\nSmall test Q4=" << Q4 << ":";
    for (int i = 0; i < 4; i++) if (pk4[i]) cout << " " << (i + 1);
    cout << " (" << bL4 << " L, priority " << bP4 << "), calls=" << c4 << "\n";
    p3Sig = 0;
    for (int i = 0; i < parameter[3]; i++) { updateSignature(p3Sig, s[i]); updateSignature(p3Sig, pr[i]); }
    for (int i = 0; i < parameter[3]; i++) if (pk1[i]) updateSignature(p3Sig, i + 1);
    updateSignature(p3Sig, bP1); updateSignature(p3Sig, bL1);
    updateSignature(p3Sig, c1); updateSignature(p3Sig, c2); updateSignature(p3Sig, c3);
    updateSignature(p3Sig, Q4);
    for (int i = 0; i < 4; i++) if (pk4[i]) updateSignature(p3Sig, i + 1);
    updateSignature(p3Sig, bP4); updateSignature(p3Sig, bL4); updateSignature(p3Sig, c4);
    cout << "P3 SIGNATURE = " << p3Sig << "\n\n";
}

// ==================== PART 4 ====================

// Returns the absolute value of integer x without using <cmath>.
// Input: x. Output: |x|.
int myAbs(int x) { return (x < 0) ? -x : x; }

// Fills dr[0..3] and dc[0..3] for direction order dir (0..7).
// Input: dir. Outputs: dr[], dc[].
void getDir(int dir, int dr[], int dc[]) {
    const char orders[8][5] = {"NESW","ESWN","SWNE","WNES","NWSE","WSEN","SENW","ENWS"};
    for (int k = 0; k < 4; k++) {
        char ch = orders[dir][k];
        if (ch == 'N')      { dr[k] = -1; dc[k] = 0; }
        else if (ch == 'E') { dr[k] = 0;  dc[k] = 1; }
        else if (ch == 'S') { dr[k] = 1;  dc[k] = 0; }
        else                { dr[k] = 0;  dc[k] = -1; }
    }
}

// Builds heights, smooths SM times, adds valley shape, wells, rocks, and rain.
// Inputs: state (by ref), ID, parameter[]. Outputs: h[][], cellType[][], rain[][].
void buildValleyMap(long long &state, long long ID, int parameter[],
                    int h[][MAXC], int cellType[][MAXC], int rain[][MAXC]) {
    int tmp[MAXR][MAXC];
    startPart(state, ID, 4);
    for (int i = 0; i < parameter[5]; i++)
        for (int j = 0; j < parameter[6]; j++) { h[i][j] = (int)rnd(state, 0, 499); cellType[i][j] = 0; }
    for (int rd = 0; rd < parameter[7]; rd++) {
        for (int i = 0; i < parameter[5]; i++) {
            for (int j = 0; j < parameter[6]; j++) {
                int sum = h[i][j], cnt = 1;
                if (i > 0)                 { sum += h[i - 1][j]; cnt++; }
                if (i + 1 < parameter[5])  { sum += h[i + 1][j]; cnt++; }
                if (j > 0)                 { sum += h[i][j - 1]; cnt++; }
                if (j + 1 < parameter[6])  { sum += h[i][j + 1]; cnt++; }
                tmp[i][j] = sum / cnt;
            }
        }
        for (int i = 0; i < parameter[5]; i++)
            for (int j = 0; j < parameter[6]; j++) h[i][j] = tmp[i][j];
    }
    int cr = (int)rnd(state, 0, parameter[5] - 1), cc = (int)rnd(state, 0, parameter[6] - 1);
    for (int i = 0; i < parameter[5]; i++)
        for (int j = 0; j < parameter[6]; j++) h[i][j] += 12 * (myAbs(i - cr) + myAbs(j - cc));
    for (int w = 0; w < parameter[9]; w++) {
        int r, c;
        do { r = (int)rnd(state, 0, parameter[5] - 1); c = (int)rnd(state, 0, parameter[6] - 1); } while (cellType[r][c] != 0);
        cellType[r][c] = 1;
    }
    for (int b = 0; b < parameter[10]; b++) {
        int r, c;
        do { r = (int)rnd(state, 0, parameter[5] - 1); c = (int)rnd(state, 0, parameter[6] - 1); } while (cellType[r][c] != 0);
        cellType[r][c] = 2;
    }
    int sr = (int)rnd(state, 0, parameter[5] - 1), sc = (int)rnd(state, 0, parameter[6] - 1);
    int P = (int)rnd(state, 60, 120);
    for (int i = 0; i < parameter[5]; i++) {
        for (int j = 0; j < parameter[6]; j++) {
            int rn = P - 6 * (myAbs(i - sr) + myAbs(j - sc));
            rain[i][j] = (rn < 0 || cellType[i][j] == 2) ? 0 : rn;
        }
    }
}

// Recursively finds the sink of (r, c) using memoization arrays memoR and memoC.
// Inputs: r, c, R, C, dir, h, cellType, memoR, memoC. Outputs: sr, sc, calls (by ref).
void findSinkMemo(int r, int c, int R, int C, int dir, const int h[][MAXC],
                  const int cellType[][MAXC], int memoR[][MAXC], int memoC[][MAXC],
                  int &sr, int &sc, long long &calls) {
    calls++;
    if (memoR[r][c] != -1) { sr = memoR[r][c]; sc = memoC[r][c]; return; }
    if (cellType[r][c] == 1) { sr = r; sc = c; memoR[r][c] = r; memoC[r][c] = c; return; }
    int dr[4], dc[4]; getDir(dir, dr, dc);
    int bestR = -1, bestC = -1, bestH = h[r][c];
    for (int k = 0; k < 4; k++) {
        int nr = r + dr[k], nc = c + dc[k];
        if (nr >= 0 && nr < R && nc >= 0 && nc < C && cellType[nr][nc] != 2 && h[nr][nc] < bestH) {
            bestH = h[nr][nc]; bestR = nr; bestC = nc;
        }
    }
    if (bestR == -1) { sr = r; sc = c; }
    else findSinkMemo(bestR, bestC, R, C, dir, h, cellType, memoR, memoC, sr, sc, calls);
    memoR[r][c] = sr; memoC[r][c] = sc;
}

// Recursively finds the sink of (r, c) without memoization.
// Inputs: r, c, R, C, dir, h, cellType. Outputs: sr, sc, calls (by ref).
void findSinkNoMemo(int r, int c, int R, int C, int dir, const int h[][MAXC],
                    const int cellType[][MAXC], int &sr, int &sc, long long &calls) {
    calls++;
    if (cellType[r][c] == 1) { sr = r; sc = c; return; }
    int dr[4], dc[4]; getDir(dir, dr, dc);
    int bestR = -1, bestC = -1, bestH = h[r][c];
    for (int k = 0; k < 4; k++) {
        int nr = r + dr[k], nc = c + dc[k];
        if (nr >= 0 && nr < R && nc >= 0 && nc < C && cellType[nr][nc] != 2 && h[nr][nc] < bestH) {
            bestH = h[nr][nc]; bestR = nr; bestC = nc;
        }
    }
    if (bestR == -1) { sr = r; sc = c; }
    else findSinkNoMemo(bestR, bestC, R, C, dir, h, cellType, sr, sc, calls);
}

// Computes basins, sorts sinks, and assigns A..Z/a..z labels and water totals.
// Inputs: R, C, dir, h, cellType, rain. Outputs: bMap, basin arrays, calls.
void computeBasins(int R, int C, int dir, const int h[][MAXC], const int cellType[][MAXC],
                   const int rain[][MAXC], char bMap[][MAXC], int bSinkR[], int bSinkC[],
                   int bCells[], long long bWater[], int &numBasins,
                   long long &callsM, long long &callsNM) {
    int memoR[MAXR][MAXC], memoC[MAXR][MAXC], sR[MAXR][MAXC], sC[MAXR][MAXC];
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) { memoR[i][j] = -1; memoC[i][j] = -1; }
    callsM = 0; callsNM = 0; numBasins = 0;
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) {
        if (cellType[i][j] == 2) continue;
        findSinkMemo(i, j, R, C, dir, h, cellType, memoR, memoC, sR[i][j], sC[i][j], callsM);
        int tr, tc; findSinkNoMemo(i, j, R, C, dir, h, cellType, tr, tc, callsNM);
        if (sR[i][j] == i && sC[i][j] == j) {
            bSinkR[numBasins] = i; bSinkC[numBasins] = j; bCells[numBasins] = 0; bWater[numBasins++] = 0;
        }
    }
    for (int i = 0; i < numBasins - 1; i++) for (int j = 0; j < numBasins - 1 - i; j++) {
        int r1 = bSinkR[j], c1 = bSinkC[j], r2 = bSinkR[j + 1], c2 = bSinkC[j + 1];
        if (h[r2][c2] < h[r1][c1] || (h[r2][c2] == h[r1][c1] && (r2 < r1 || (r2 == r1 && c2 < c1)))) {
            bSinkR[j] = r2; bSinkC[j] = c2; bSinkR[j + 1] = r1; bSinkC[j + 1] = c1;
        }
    }
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) {
        if (cellType[i][j] == 2) { bMap[i][j] = '#'; continue; }
        for (int b = 0; b < numBasins; b++) if (sR[i][j] == bSinkR[b] && sC[i][j] == bSinkC[b]) {
            bMap[i][j] = (b < 26) ? ('A' + b) : ('a' + b - 26);
            bCells[b]++; bWater[b] += (long long)rain[i][j] * 200; break;
        }
    }
}

// Prints the flow map, basin map, basin summary table, and call counts.
// Inputs: R, C, dir, h, cellType, bMap, basin arrays, numBasins, calls. Output: prints Part 4 maps/table.
void printBasins(int R, int C, int dir, const int h[][MAXC], const int cellType[][MAXC],
                 const char bMap[][MAXC], const int bSinkR[], const int bSinkC[],
                 const int bCells[], const long long bWater[], int numBasins,
                 long long callsM, long long callsNM) {
    int dr[4], dc[4]; getDir(dir, dr, dc);
    cout << "Flow Map:\n";
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            char ch = (cellType[i][j] == 2) ? '#' : (cellType[i][j] == 1) ? 'W' : 'o';
            if (cellType[i][j] == 0) {
                int br = -1, bc = -1, bh = h[i][j];
                for (int k = 0; k < 4; k++) {
                    int nr = i + dr[k], nc = j + dc[k];
                    if (nr >= 0 && nr < R && nc >= 0 && nc < C && cellType[nr][nc] != 2 && h[nr][nc] < bh) {
                        bh = h[nr][nc]; br = nr; bc = nc;
                    }
                }
                if (br != -1) ch = (br < i) ? '^' : (br > i) ? 'v' : (bc > j) ? '>' : '<';
            }
            cout << ch << " ";
        }
        cout << "\n";
    }
    cout << "Basin Map:\n";
    for (int i = 0; i < R; i++) { for (int j = 0; j < C; j++) cout << bMap[i][j] << " "; cout << "\n"; }
    for (int b = 0; b < numBasins; b++) {
        char nm = (b < 26) ? ('A' + b) : ('a' + b - 26);
        cout << "Basin " << nm << ": sink (" << bSinkR[b] << "," << bSinkC[b] << "), h=" << h[bSinkR[b]][bSinkC[b]]
             << ", " << ((cellType[bSinkR[b]][bSinkC[b]] == 1) ? "WELL" : "NATURAL")
             << ", cells=" << bCells[b] << ", water=" << bWater[b] << "\n";
    }
    cout << "Calls: with memory = " << callsM << ", without memory = " << callsNM << "\n";
}

// Builds and displays Part 4 valley map, basins, and P4 SIGNATURE.
// Inputs: state, ID, parameter[]. Outputs: map/basin arrays, numBasins, p4Sig (by ref).
void displayPart4(long long &state, long long ID, int parameter[], int h[][MAXC],
                  int cellType[][MAXC], int rain[][MAXC], char bMap[][MAXC],
                  int bSinkR[], int bSinkC[], int bCells[], long long bWater[],
                  int &numBasins, long long &p4Sig) {
    long long callsM = 0, callsNM = 0;
    buildValleyMap(state, ID, parameter, h, cellType, rain);
    cout << "--- Part 4: Map the Valley ---\nHeight Map:\n";
    for (int i = 0; i < parameter[5]; i++) {
        for (int j = 0; j < parameter[6]; j++) cout << setw(4) << h[i][j];
        cout << "\n";
    }
    computeBasins(parameter[5], parameter[6], parameter[8], h, cellType, rain,
                  bMap, bSinkR, bSinkC, bCells, bWater, numBasins, callsM, callsNM);
    printBasins(parameter[5], parameter[6], parameter[8], h, cellType, bMap,
                bSinkR, bSinkC, bCells, bWater, numBasins, callsM, callsNM);
    p4Sig = 0;
    for (int i = 0; i < parameter[5]; i++)
        for (int j = 0; j < parameter[6]; j++) updateSignature(p4Sig, h[i][j]);
    for (int i = 0; i < parameter[5]; i++)
        for (int j = 0; j < parameter[6]; j++) updateSignature(p4Sig, (int)bMap[i][j]);
    for (int b = 0; b < numBasins; b++) {
        updateSignature(p4Sig, bSinkR[b]); updateSignature(p4Sig, bSinkC[b]);
        updateSignature(p4Sig, bCells[b]); updateSignature(p4Sig, bWater[b]);
    }
    updateSignature(p4Sig, callsM); updateSignature(p4Sig, callsNM);
    cout << "P4 SIGNATURE = " << p4Sig << "\n\n";
}

// Reads a custom R x C height map from cin and prints flow/basin analysis.
// Inputs: R, C, parameter[]. Output: prints flow map, basin map, table, and calls.
void runTestMap(int R, int C, int parameter[]) {
    int h[MAXR][MAXC], cellType[MAXR][MAXC], rain[MAXR][MAXC], bSinkR[60], bSinkC[60], bCells[60], numB = 0;
    char bMap[MAXR][MAXC];
    long long bWater[60], cM = 0, cNM = 0;
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) { cin >> h[i][j]; cellType[i][j] = 0; rain[i][j] = 0; }
    cin.ignore(1000, '\n');
    computeBasins(R, C, parameter[8], h, cellType, rain, bMap, bSinkR, bSinkC, bCells, bWater, numB, cM, cNM);
    printBasins(R, C, parameter[8], h, cellType, bMap, bSinkR, bSinkC, bCells, bWater, numB, cM, cNM);
}

// // ==================== PART 5 ====================

// // Multiplies n x n matrices A and B modulo 1000003 into C.
// // Inputs: n, A[][], B[][]. Output: C[][].
// void matMul(int n, const long long A[][MAXNR], const long long B[][MAXNR], long long C[][MAXNR]) {
//     long long T[MAXNR][MAXNR];
//     for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
//         long long sum = 0;
//         for (int k = 0; k < n; k++) sum = (sum + (A[i][k] * B[k][j]) % MOD_WALK) % MOD_WALK;
//         T[i][j] = sum;
//     }
//     for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) C[i][j] = T[i][j];
// }

// // Recursively computes A^k via binary exponentiation and counts multiplications.
// // Inputs: n, A[][], k. Outputs: P[][], mults (by ref).
// void matPowerRec(int n, const long long A[][MAXNR], int k, long long P[][MAXNR], int &mults) {
//     if (k == 1) {
//         for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) P[i][j] = A[i][j];
//         return;
//     }
//     long long H[MAXNR][MAXNR];
//     matPowerRec(n, A, k / 2, H, mults);
//     matMul(n, H, H, P); mults++;
//     if (k % 2 == 1) { matMul(n, P, A, P); mults++; }
// }

// // Recursively computes determinant of s x s matrix m[][] by cofactor expansion.
// // Inputs: s, m[][]. Outputs: determinant, calls (by ref).
// long long detRec(int s, const long long m[][MAXNR], long long &calls) {
//     calls++;
//     if (s == 1) return m[0][0];
//     long long total = 0, sub[MAXNR][MAXNR];
//     for (int col = 0; col < s; col++) {
//         for (int r = 1; r < s; r++) {
//             int sc = 0;
//             for (int c = 0; c < s; c++) if (c != col) sub[r - 1][sc++] = m[r][c];
//         }
//         long long d = detRec(s - 1, sub, calls);
//         total += (col % 2 == 0) ? (m[0][col] * d) : (-m[0][col] * d);
//     }
//     return total;
// }

// // Recursively visits all reservoirs reachable from u in adjacency matrix adj[][].
// // Inputs: u, n, adj[][]. Output: marks vis[].
// void visitRec(int u, int n, const int adj[][MAXNR], int vis[]) {
//     vis[u] = 1;
//     for (int v = 0; v < n; v++) if (adj[u][v] && !vis[v]) visitRec(v, n, adj, vis);
// }

// // Recursively tries every group of (n - 1) pipes to count connected spanning trees.
// // Inputs: idx, chosen, n, numPipes, pu[], pv[], adj[][]. Outputs: groupsChecked, plansFound.
// void tryGroupsRec(int idx, int chosen, int n, int numPipes, const int pu[], const int pv[],
//                   int adj[][MAXNR], long long &groupsChecked, long long &plansFound) {
//     if (chosen == n - 1) {
//         groupsChecked++;
//         int vis[MAXNR]; for (int i = 0; i < n; i++) vis[i] = 0;
//         visitRec(0, n, adj, vis);
//         bool all = true; for (int i = 0; i < n; i++) if (!vis[i]) all = false;
//         if (all) plansFound++;
//         return;
//     }
//     if (idx == numPipes || (numPipes - idx) < (n - 1 - chosen)) return;
//     adj[pu[idx]][pv[idx]] = 1; adj[pv[idx]][pu[idx]] = 1;
//     tryGroupsRec(idx + 1, chosen + 1, n, numPipes, pu, pv, adj, groupsChecked, plansFound);
//     adj[pu[idx]][pv[idx]] = 0; adj[pv[idx]][pu[idx]] = 0;
//     tryGroupsRec(idx + 1, chosen, n, numPipes, pu, pv, adj, groupsChecked, plansFound);
// }

// // Builds Part 5 pipe network, computes walks A^K and pipe plans, and prints P5 SIGNATURE.
// // Inputs: state (by ref), ID, parameter[]. Output: sets p5Sig (by ref).

// ==================== PART 5 ====================

// Multiplies n x n matrices A and B modulo 1000003 into C.
// Inputs: n, A[][], B[][]. Output: C[][].
void matMul(int n, const long long A[][MAXNR], const long long B[][MAXNR], long long C[][MAXNR]) {
    long long T[MAXNR][MAXNR];
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
        long long sum = 0;
        for (int k = 0; k < n; k++) sum = (sum + (A[i][k] * B[k][j]) % MOD_WALK) % MOD_WALK;
        T[i][j] = sum;
    }
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) C[i][j] = T[i][j];
}

// Recursively computes A^k via binary exponentiation and counts multiplications.
// Inputs: n, A[][], k. Outputs: P[][], mults (by ref).
void matPowerRec(int n, const long long A[][MAXNR], int k, long long P[][MAXNR], int &mults) {
    if (k == 1) {
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) P[i][j] = A[i][j];
        return;
    }
    long long H[MAXNR][MAXNR];
    matPowerRec(n, A, k / 2, H, mults);
    matMul(n, H, H, P); mults++;
    if (k % 2 == 1) { matMul(n, P, A, P); mults++; }
}

// Recursively computes determinant of s x s matrix m[][] by cofactor expansion.
// Inputs: s, m[][]. Outputs: determinant, calls (by ref).
long long detRec(int s, const long long m[][MAXNR], long long &calls) {
    calls++;
    if (s == 1) return m[0][0];
    long long total = 0, sub[MAXNR][MAXNR];
    for (int col = 0; col < s; col++) {
        for (int r = 1; r < s; r++) {
            int sc = 0;
            for (int c = 0; c < s; c++) if (c != col) sub[r - 1][sc++] = m[r][c];
        }
        long long d = detRec(s - 1, sub, calls);
        total += (col % 2 == 0) ? (m[0][col] * d) : (-m[0][col] * d);
    }
    return total;
}

// Recursively visits all reservoirs reachable from u in adjacency matrix adj[][].
// Inputs: u, n, adj[][]. Output: marks vis[].
void visitRec(int u, int n, const int adj[][MAXNR], int vis[]) {
    vis[u] = 1;
    for (int v = 0; v < n; v++) if (adj[u][v] && !vis[v]) visitRec(v, n, adj, vis);
}

// Recursively tries every group of (n - 1) pipes to count connected spanning trees.
// Inputs: idx, chosen, n, numPipes, pu[], pv[], adj[][]. Outputs: groupsChecked, plansFound.
void tryGroupsRec(int idx, int chosen, int n, int numPipes, const int pu[], const int pv[],
                  int adj[][MAXNR], long long &groupsChecked, long long &plansFound) {
    if (chosen == n - 1) {
        groupsChecked++;
        int vis[MAXNR]; for (int i = 0; i < n; i++) vis[i] = 0;
        visitRec(0, n, adj, vis);
        bool all = true; for (int i = 0; i < n; i++) if (!vis[i]) all = false;
        if (all) plansFound++;
        return;
    }
    if (idx == numPipes || (numPipes - idx) < (n - 1 - chosen)) return;
    adj[pu[idx]][pv[idx]] = 1; adj[pv[idx]][pu[idx]] = 1;
    tryGroupsRec(idx + 1, chosen + 1, n, numPipes, pu, pv, adj, groupsChecked, plansFound);
    adj[pu[idx]][pv[idx]] = 0; adj[pv[idx]][pu[idx]] = 0;
    tryGroupsRec(idx + 1, chosen, n, numPipes, pu, pv, adj, groupsChecked, plansFound);
}

// Prints all required Part 5 tables, matrices, and counts.
// Inputs: network sizes, pipe list, degrees, matrices A, A^2, W1, and method counts. Output: stdout.
void printPart5(int nr, int K, int numPipes, const int pu[], const int pv[],
                const int deg[], const long long A[][MAXNR], const long long A2[][MAXNR],
                const long long W1[][MAXNR], int m1, int m2, long long plans1,
                long long detCalls, long long plans2, long long groups) {
    cout << "--- Part 5: Connect the Reservoirs ---\n" << numPipes << " pipes:";
    for (int i = 0; i < numPipes; i++) cout << " " << (char)('A' + pu[i]) << (char)('A' + pv[i]);
    cout << "\nMatrix A:\n";
    for (int i = 0; i < nr; i++) {
        for (int j = 0; j < nr; j++) cout << setw(2) << A[i][j];
        cout << "\n";
    }
    cout << "Pipes per reservoir:";
    for (int i = 0; i < nr; i++) cout << " " << (char)('A' + i) << "=" << deg[i];
    cout << "\nDiagonal of A^2:";
    for (int i = 0; i < nr; i++) cout << " " << A2[i][i];
    cout << "\nW (K=" << K << "):\n";
    for (int i = 0; i < nr; i++) {
        for (int j = 0; j < nr; j++) cout << setw(8) << W1[i][j];
        cout << "\n";
    }
    cout << "Mults: M1=" << m1 << ", M2=" << m2 << "\nPlans: det=" << plans1
         << " (calls=" << detCalls << "), brute=" << plans2 << " (groups=" << groups << ")\n";
}

// Builds Part 5 pipe network, computes walks A^K and pipe plans, and prints P5 SIGNATURE.
// Inputs: state (by ref), ID, parameter[]. Output: sets p5Sig (by ref).
void displayPart5(long long &state, long long ID, int parameter[], long long &p5Sig) {
    long long A[MAXNR][MAXNR], A2[MAXNR][MAXNR], W1[MAXNR][MAXNR], W2[MAXNR][MAXNR], L[MAXNR][MAXNR];
    int pu[70], pv[70], numPipes = 0, m1 = 0, m2 = 0, adj[MAXNR][MAXNR], deg[MAXNR];
    int nr = parameter[11], K = parameter[12];
    for (int i = 0; i < nr; i++) {
        deg[i] = 0;
        for (int j = 0; j < nr; j++) { A[i][j] = 0; adj[i][j] = 0; }
    }
    startPart(state, ID, 5);
    for (int u = 0; u < nr; u++) for (int v = u + 1; v < nr; v++)
        if (rnd(state, 1, 100) <= 40) { A[u][v] = 1; A[v][u] = 1; }
    for (int v = 1; v < nr; v++) {
        bool has = false; for (int u = 0; u < v; u++) if (A[u][v]) has = true;
        if (!has) { A[v - 1][v] = 1; A[v][v - 1] = 1; }
    }
    for (int u = 0; u < nr; u++) for (int v = u + 1; v < nr; v++)
        if (A[u][v]) { pu[numPipes] = u; pv[numPipes++] = v; deg[u]++; deg[v]++; }
    matMul(nr, A, A, A2);
    for (int i = 0; i < nr; i++) for (int j = 0; j < nr; j++) W1[i][j] = A[i][j];
    for (int s = 1; s < K; s++) { matMul(nr, W1, A, W1); m1++; }
    matPowerRec(nr, A, K, W2, m2);
    for (int i = 0; i < nr - 1; i++) for (int j = 0; j < nr - 1; j++)
        L[i][j] = (i == j) ? deg[i] : (A[i][j] ? -1 : 0);
    long long detCalls = 0, plans1 = detRec(nr - 1, L, detCalls), groups = 0, plans2 = 0;
    tryGroupsRec(0, 0, nr, numPipes, pu, pv, adj, groups, plans2);
    printPart5(nr, K, numPipes, pu, pv, deg, A, A2, W1, m1, m2, plans1, detCalls, plans2, groups);
    p5Sig = 0; updateSignature(p5Sig, nr); updateSignature(p5Sig, numPipes);
    for (int i = 0; i < numPipes; i++) { updateSignature(p5Sig, pu[i]); updateSignature(p5Sig, pv[i]); }
    for (int i = 0; i < nr; i++) for (int j = 0; j < nr; j++) updateSignature(p5Sig, W1[i][j]);
    updateSignature(p5Sig, m1); updateSignature(p5Sig, m2); updateSignature(p5Sig, plans1);
    updateSignature(p5Sig, detCalls); updateSignature(p5Sig, groups); updateSignature(p5Sig, plans2);
    cout << "P5 SIGNATURE = " << p5Sig << "\n\n";
}


// Reads n reservoirs and m pipes from cin and prints pipe plans by both methods.
// Inputs: n, m. Output: prints determinant and brute-force plan counts.
void runTestPipes(int n, int m) {
    long long A[MAXNR][MAXNR], L[MAXNR][MAXNR], detCalls = 0, plans1 = 1, groups = 0, plans2 = 0;
    int pu[70], pv[70], numPipes = 0, adj[MAXNR][MAXNR];
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) { A[i][j] = 0; adj[i][j] = 0; }
    for (int i = 0; i < m; i++) {
        char c1, c2; cin >> c1 >> c2;
        int u = (c1 >= 'a') ? (c1 - 'a') : (c1 - 'A'), v = (c2 >= 'a') ? (c2 - 'a') : (c2 - 'A');
        if (u > v) { int t = u; u = v; v = t; }
        if (u >= 0 && v < n && u != v && !A[u][v]) { A[u][v] = 1; A[v][u] = 1; pu[numPipes] = u; pv[numPipes++] = v; }
    }
    if (m > 0) cin.ignore(1000, '\n');
    if (n > 1) {
        for (int i = 0; i < n - 1; i++) for (int j = 0; j < n - 1; j++) {
            int deg = 0; for (int k = 0; k < n; k++) deg += (int)A[i][k];
            L[i][j] = (i == j) ? deg : (A[i][j] ? -1 : 0);
        }
        plans1 = detRec(n - 1, L, detCalls);
        tryGroupsRec(0, 0, n, numPipes, pu, pv, adj, groups, plans2);
    } else plans2 = 1;
    cout << "TESTPIPES (" << n << "," << m << "): det=" << plans1 << " (calls=" << detCalls
         << "), brute=" << plans2 << " (groups=" << groups << ")\n";
}

// ==================== PART 6 ====================
// ==================== PART 6 ====================

// Returns the number of characters in null-terminated C-string s[].
// Input: s[]. Output: length of s.
int strLen(const char s[]) {
    int len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

// Compares two null-terminated C-strings for exact equality.
// Inputs: a[], b[]. Output: true if equal.
bool strEq(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return false;
        }
        i++;
    }
    return a[i] == b[i];
}

// Copies null-terminated C-string src[] into dst[].
// Inputs: dst[], src[]. Output: fills dst[].
void strCopy(char dst[], const char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

// Converts all lowercase letters in s[] to uppercase in place.
// Input/Output: s[].
void toUpperStr(char s[]) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = s[i] - 'a' + 'A';
        }
    }
}

// Splits line[] into whitespace-separated words stored in w[0..9].
// Inputs: line[], w[][]. Output: number of words found.
int splitWords(const char line[], char w[][MAXLINE]) {
    int wc = 0;
    int i = 0;

    while (line[i] != '\0') {
        while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r') {
            i++;
        }
        if (line[i] == '\0') {
            break;
        }

        int j = 0;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' && line[i] != '\r') {
            if (wc < 10) {
                w[wc][j] = line[i];
                j++;
            }
            i++;
        }

        if (wc < 10) {
            w[wc][j] = '\0';
            wc++;
        }
    }
    return wc;
}

// Parses a non-negative integer (max 9 digits); returns false if invalid.
// Input: s[]. Outputs: val (by ref), bool success.
bool parseNum(const char s[], long long &val) {
    int len = strLen(s);
    if (len == 0 || len > 9) {
        return false;
    }

    val = 0;
    for (int i = 0; i < len; i++) {
        if (s[i] < '0' || s[i] > '9') {
            return false;
        }
        val = val * 10 + (s[i] - '0');
    }
    return true;
}

// Looks up word[] in the command table cmds[0..14].
// Inputs: word[], cmds[][]. Output: command index 0..14, or -1 if not found.
int findCommand(const char word[], const char cmds[][10]) {
    for (int k = 0; k < 15; k++) {
        if (strEq(word, cmds[k])) {
            return k;
        }
    }
    return -1;
}

// Encodes bMap[][] into an RLE SMS report and computes length, SMS count, and hash.
// Inputs: ID, parameter[], bMap[][]. Outputs: rpt[], rptLen, sms, hash (by ref).
void encodeSMS(long long ID, int parameter[], const char bMap[][MAXC],
               char rpt[], int &rptLen, int &sms, long long &hash) {
    int pos = 0;
    const char hdr[6] = "KAREZ";

    for (int i = 0; i < 5; i++) {
        rpt[pos++] = hdr[i];
    }

    long long d = 100000;
    for (int i = 0; i < 6; i++) {
        rpt[pos++] = '0' + (int)((ID / d) % 10);
        d /= 10;
    }
    rpt[pos++] = ':';

    for (int r = 0; r < parameter[5]; r++) {
        int c = 0;
        while (c < parameter[6]) {
            char ch = bMap[r][c];
            int cnt = 0;
            while (c < parameter[6] && bMap[r][c] == ch) {
                cnt++;
                c++;
            }
            if (cnt > 1) {
                if (cnt >= 10) rpt[pos++] = '0' + (cnt / 10);
                rpt[pos++] = '0' + (cnt % 10);
            }
            rpt[pos++] = ch;
        }
        if (r < parameter[5] - 1) rpt[pos++] = '/';
    }

    rpt[pos] = '\0';
    rptLen = pos;
    sms = (rptLen + 159) / 160;

    hash = 0;
    for (int i = 0; i < rptLen; i++) {
        hash = (hash * 131 + (int)rpt[i]) % MOD_SIG;
    }
}

// Decodes RLE report rpt[] and verifies that it matches bMap[][] exactly.
// Inputs: parameter[], bMap[][], rpt[]. Output: true if round-trip matches.
bool verifySMS(int parameter[], const char bMap[][MAXC], const char rpt[]) {
    int p = 12;

    for (int r = 0; r < parameter[5]; r++) {
        int c = 0;

        while (rpt[p] != '\0' && rpt[p] != '/') {
            int cnt = 0;
            while (rpt[p] >= '0' && rpt[p] <= '9') {
                cnt = cnt * 10 + (rpt[p] - '0');
                p++;
            }
            if (cnt == 0) cnt = 1;

            char ch = rpt[p++];
            for (int k = 0; k < cnt; k++) {
                if (c >= parameter[6] || bMap[r][c] != ch) {
                    return false;
                }
                c++;
            }
        }

        if (c != parameter[6]) {
            return false;
        }
        if (r < parameter[5] - 1) {
            if (rpt[p] != '/') return false;
            p++;
        }
    }
    return true;
}

// Distributes one basin's water among mohallas located in basin bn.
// Inputs: parameter[], bn, basinWater, mBasin[], demand[]. Outputs: mRecv[], delivered, waterLeft.
void supplyBasin(int parameter[], char bn, long long basinWater,
                 const char mBasin[], const long long demand[],
                 long long mRecv[], long long &delivered, long long &waterLeft) {
    int idx[20];
    int cnt = 0;
    long long subD[20];
    long long subA[20];
    long long totD = 0;

    for (int i = 0; i < parameter[0]; i++) {
        if (mBasin[i] == bn) {
            idx[cnt] = i;
            subD[cnt] = demand[i];
            cnt++;
            totD += demand[i];
        }
    }

    if (cnt == 0) {
        waterLeft += basinWater;
        return;
    }

    if (totD <= basinWater) {
        for (int k = 0; k < cnt; k++) {
            mRecv[idx[k]] = subD[k];
            delivered += subD[k];
        }
        waterLeft += (basinWater - totD);
    } else {
        runPolicyB(cnt, basinWater, totD, subD, subA);
        for (int k = 0; k < cnt; k++) {
            mRecv[idx[k]] = subA[k];
            delivered += subA[k];
        }
    }
}

// Runs Part 6 SMS report, basin water supply table, and computes P6 SIGNATURE.
// Inputs: ID, parameter[], mohalla/map/basin data, show. Output: sets p6Sig (by ref).
void displayPart6(long long ID, int parameter[], const char L1[], const char L2[],
                  const int num[], const int LR[], const int LC[], const long long demand[],
                  const int cellType[][MAXC], const char bMap[][MAXC], int numBasins,
                  const long long bWater[], long long &p6Sig, bool show) {
    char rpt[1200];
    char mBasin[20];
    int rptLen = 0, sms = 0, cutOff = 0;
    long long hash = 0, delivered = 0, waterLeft = 0;
    long long mRecv[20];

    if (show) cout << "--- Part 6: The Control Room ---\n";

    encodeSMS(ID, parameter, bMap, rpt, rptLen, sms, hash);
    bool roundOk = verifySMS(parameter, bMap, rpt);

    if (show) {
        cout << "SMS: " << rpt << "\n";
        cout << "Length " << rptLen << ", SMS needed " << sms << ", hash " << hash << "\n";
        cout << "ROUND TRIP: " << (roundOk ? "OK" : "FAILED") << "\n";
    }

    for (int i = 0; i < parameter[0]; i++) {
        int r = (LR[i] * parameter[5]) / 100;
        int c = (LC[i] * parameter[6]) / 100;
        if (cellType[r][c] == 2) {
            mBasin[i] = '#';
            mRecv[i] = 0;
            cutOff++;
        } else {
            mBasin[i] = bMap[r][c];
        }
    }

    for (int b = 0; b < numBasins; b++) {
        char bn = (b < 26) ? ('A' + b) : ('a' + b - 26);
        supplyBasin(parameter, bn, bWater[b], mBasin, demand, mRecv, delivered, waterLeft);
    }

    p6Sig = 0;
    updateSignature(p6Sig, rptLen);
    updateSignature(p6Sig, sms);
    updateSignature(p6Sig, hash);

    for (int i = 0; i < parameter[0]; i++) {
        if (show) {
            cout << (i + 1) << ". " << L1[i] << L2[i] << "-" << num[i] << " "
                 << mBasin[i] << " " << demand[i] << " " << mRecv[i] << " "
                 << ((mRecv[i] * 100) / demand[i]) << "%\n";
        }
        updateSignature(p6Sig, (int)mBasin[i]);
        updateSignature(p6Sig, mRecv[i]);
    }

    updateSignature(p6Sig, delivered);
    updateSignature(p6Sig, waterLeft);

    if (show) {
        cout << "Delivered " << delivered << " L, cut off " << cutOff
             << ", water left " << waterLeft << " L\n";
        cout << "P6 SIGNATURE = " << p6Sig << "\n\n";
    }
}

// Silently computes P0 and P1 signatures and generates mohalla data for SIGN.
// Inputs: state, ID, parameter[]. Outputs: mohalla arrays, D, p0Sig, p1Sig (by ref).
void sigPart01(long long &state, long long ID, int parameter[], char type[], int size[],
               long long demand[], char L1[], char L2[], int num[], int LR[], int LC[],
               long long &D, long long &p0Sig, long long &p1Sig) {
    p0Sig = 0;
    for (int i = 0; i < 13; i++) {
        updateSignature(p0Sig, parameter[i]);
    }

    generateMohallas(state, ID, parameter, type, size, demand, L1, L2, num, LR, LC, D);

    p1Sig = 0;
    for (int i = 0; i < parameter[0]; i++) {
        int tNum = (type[i] == 'H') ? 1 : (type[i] == 'S') ? 2 : (type[i] == 'R') ? 3 : 4;
        updateSignature(p1Sig, tNum);
        updateSignature(p1Sig, size[i]);
        updateSignature(p1Sig, (int)L1[i]);
        updateSignature(p1Sig, (int)L2[i]);
        updateSignature(p1Sig, (int)'-');
        updateSignature(p1Sig, '0' + (num[i] / 100));
        updateSignature(p1Sig, '0' + (num[i] / 10) % 10);
        updateSignature(p1Sig, '0' + (num[i] % 10));
        updateSignature(p1Sig, LR[i]);
        updateSignature(p1Sig, LC[i]);
        updateSignature(p1Sig, demand[i]);
    }
    updateSignature(p1Sig, D);
}

// Silently computes P2 SIGNATURE for SIGN.
// Inputs: parameter[], D, type[], demand[]. Output: p2Sig (by ref).
void sigPart2(int parameter[], long long D, const char type[], const long long demand[],
              long long &p2Sig) {
    long long V = (D * parameter[1]) / 100;
    long long allocA[20], allocB[20], sortedD[20];
    int order[20];
    int fA, zA, mA, aA, fB, zB, mB, aB;

    runPolicyA(parameter, V, type, demand, order, allocA);
    runPolicyB(parameter[0], V, D, demand, allocB);
    computeMeasures(parameter, demand, allocA, fA, zA, mA, aA);
    computeMeasures(parameter, demand, allocB, fB, zB, mB, aB);

    p2Sig = 0;
    updateSignature(p2Sig, V);
    for (int i = 0; i < parameter[0]; i++) updateSignature(p2Sig, allocA[i]);
    for (int i = 0; i < parameter[0]; i++) updateSignature(p2Sig, allocB[i]);

    updateSignature(p2Sig, fA); updateSignature(p2Sig, zA);
    updateSignature(p2Sig, mA); updateSignature(p2Sig, aA);
    updateSignature(p2Sig, fB); updateSignature(p2Sig, zB);
    updateSignature(p2Sig, mB); updateSignature(p2Sig, aB);

    sortDemands(parameter, demand, sortedD);
    long long X[3] = {V / parameter[0], 50000, 250000};

    for (int k = 0; k < 3; k++) {
        int bCmp = 0, lCmp = 0;
        int bAns = binaryCountLE(parameter, sortedD, X[k], bCmp);
        linearCountLE(parameter, sortedD, X[k], lCmp);

        updateSignature(p2Sig, X[k]);
        updateSignature(p2Sig, bAns);
        updateSignature(p2Sig, bCmp);
        updateSignature(p2Sig, lCmp);
    }
}

// Silently computes P3 SIGNATURE for SIGN.
// Inputs: state (by ref), ID, parameter[]. Output: p3Sig (by ref).
void sigPart3(long long &state, long long ID, int parameter[], long long &p3Sig) {
    int s[20], pr[20], remP[21], cur[20];
    int pk1[20], pk2[20], pk3[20], pk4[20];

    startPart(state, ID, 3);
    for (int j = 0; j < parameter[3]; j++) {
        s[j] = (int)rnd(state, 10, 90) * 100;
        pr[j] = (int)rnd(state, 1, 9);
        pk1[j] = 0;
        pk2[j] = 0;
        pk3[j] = 0;
    }

    remP[parameter[3]] = 0;
    for (int i = parameter[3] - 1; i >= 0; i--) {
        remP[i] = remP[i + 1] + pr[i];
    }

    int bP1 = 0, bL1 = 0, bP2 = 0, bL2 = 0, bP3 = 0, bL3 = 0, bP4 = 0, bL4 = 0;
    long long c1 = 0, c2 = 0, c3 = 0, c4 = 0;

    solveTanker(1, 0, parameter[3], parameter[4], s, pr, remP, 0, 0, cur, bP1, bL1, pk1, c1);
    solveTanker(2, 0, parameter[3], parameter[4], s, pr, remP, 0, 0, cur, bP2, bL2, pk2, c2);
    solveTanker(3, 0, parameter[3], parameter[4], s, pr, remP, 0, 0, cur, bP3, bL3, pk3, c3);

    int Q4 = (s[0] + s[1] + s[2] + s[3]) / 2;
    for (int i = 0; i < 4; i++) pk4[i] = 0;
    solveTanker(2, 0, 4, Q4, s, pr, remP, 0, 0, cur, bP4, bL4, pk4, c4);

    p3Sig = 0;
    for (int i = 0; i < parameter[3]; i++) {
        updateSignature(p3Sig, s[i]);
        updateSignature(p3Sig, pr[i]);
    }
    for (int i = 0; i < parameter[3]; i++) {
        if (pk1[i]) updateSignature(p3Sig, i + 1);
    }
    updateSignature(p3Sig, bP1); updateSignature(p3Sig, bL1);
    updateSignature(p3Sig, c1);  updateSignature(p3Sig, c2);
    updateSignature(p3Sig, c3);  updateSignature(p3Sig, Q4);

    for (int i = 0; i < 4; i++) {
        if (pk4[i]) updateSignature(p3Sig, i + 1);
    }
    updateSignature(p3Sig, bP4);
    updateSignature(p3Sig, bL4);
    updateSignature(p3Sig, c4);
}

// Silently computes P4 SIGNATURE and populates map/basin arrays for SIGN.
// Inputs: state, ID, parameter[]. Outputs: map/basin arrays, numBasins, p4Sig (by ref).
void sigPart4(long long &state, long long ID, int parameter[], int h[][MAXC],
              int cellType[][MAXC], int rain[][MAXC], char bMap[][MAXC], int bSinkR[],
              int bSinkC[], int bCells[], long long bWater[], int &numBasins, long long &p4Sig) {
    long long callsM = 0;
    long long callsNM = 0;

    buildValleyMap(state, ID, parameter, h, cellType, rain);
    computeBasins(parameter[5], parameter[6], parameter[8], h, cellType, rain,
                  bMap, bSinkR, bSinkC, bCells, bWater, numBasins, callsM, callsNM);

    p4Sig = 0;
    for (int i = 0; i < parameter[5]; i++) {
        for (int j = 0; j < parameter[6]; j++) {
            updateSignature(p4Sig, h[i][j]);
        }
    }
    for (int i = 0; i < parameter[5]; i++) {
        for (int j = 0; j < parameter[6]; j++) {
            updateSignature(p4Sig, (int)bMap[i][j]);
        }
    }
    for (int b = 0; b < numBasins; b++) {
        updateSignature(p4Sig, bSinkR[b]);
        updateSignature(p4Sig, bSinkC[b]);
        updateSignature(p4Sig, bCells[b]);
        updateSignature(p4Sig, bWater[b]);
    }
    updateSignature(p4Sig, callsM);
    updateSignature(p4Sig, callsNM);
}

// Generates the Part 5 pipe matrix, pipe list, and reservoir degrees for SIGN.
// Inputs: state (by ref), ID, nr. Outputs: A[][], pu[], pv[], deg[], numPipes (by ref).
void buildPipesForSig(long long &state, long long ID, int nr, long long A[][MAXNR],
                      int pu[], int pv[], int deg[], int &numPipes) {
    numPipes = 0;
    for (int i = 0; i < nr; i++) {
        deg[i] = 0;
        for (int j = 0; j < nr; j++) A[i][j] = 0;
    }

    startPart(state, ID, 5);

    for (int u = 0; u < nr; u++) {
        for (int v = u + 1; v < nr; v++) {
            if (rnd(state, 1, 100) <= 40) {
                A[u][v] = 1;
                A[v][u] = 1;
            }
        }
    }

    for (int v = 1; v < nr; v++) {
        bool has = false;
        for (int u = 0; u < v; u++) {
            if (A[u][v]) has = true;
        }
        if (!has) {
            A[v - 1][v] = 1;
            A[v][v - 1] = 1;
        }
    }

    for (int u = 0; u < nr; u++) {
        for (int v = u + 1; v < nr; v++) {
            if (A[u][v]) {
                pu[numPipes] = u;
                pv[numPipes] = v;
                numPipes++;
                deg[u]++;
                deg[v]++;
            }
        }
    }
}

// Silently computes P5 SIGNATURE for SIGN.
// Inputs: state (by ref), ID, parameter[]. Output: p5Sig (by ref).
void sigPart5(long long &state, long long ID, int parameter[], long long &p5Sig) {
    long long A[MAXNR][MAXNR], W1[MAXNR][MAXNR], W2[MAXNR][MAXNR], L[MAXNR][MAXNR];
    int pu[70], pv[70], deg[MAXNR], adj[MAXNR][MAXNR];
    int nr = parameter[11], K = parameter[12];
    int numPipes = 0, m1 = 0, m2 = 0;

    buildPipesForSig(state, ID, nr, A, pu, pv, deg, numPipes);

    for (int i = 0; i < nr; i++) {
        for (int j = 0; j < nr; j++) {
            W1[i][j] = A[i][j];
            adj[i][j] = 0;
        }
    }

    for (int s = 1; s < K; s++) {
        matMul(nr, W1, A, W1);
        m1++;
    }
    matPowerRec(nr, A, K, W2, m2);

    for (int i = 0; i < nr - 1; i++) {
        for (int j = 0; j < nr - 1; j++) {
            L[i][j] = (i == j) ? deg[i] : (A[i][j] ? -1 : 0);
        }
    }

    long long detCalls = 0, groups = 0, plans2 = 0;
    long long plans1 = detRec(nr - 1, L, detCalls);
    tryGroupsRec(0, 0, nr, numPipes, pu, pv, adj, groups, plans2);

    p5Sig = 0;
    updateSignature(p5Sig, nr);
    updateSignature(p5Sig, numPipes);
    for (int i = 0; i < numPipes; i++) {
        updateSignature(p5Sig, pu[i]);
        updateSignature(p5Sig, pv[i]);
    }
    for (int i = 0; i < nr; i++) {
        for (int j = 0; j < nr; j++) {
            updateSignature(p5Sig, W1[i][j]);
        }
    }
    updateSignature(p5Sig, m1);       updateSignature(p5Sig, m2);
    updateSignature(p5Sig, plans1);   updateSignature(p5Sig, detCalls);
    updateSignature(p5Sig, groups);   updateSignature(p5Sig, plans2);
}

// Searches for a mohalla code using binary search and prints details + comparisons.
// Inputs: parameter[], mohalla arrays, target code. Output: prints match or not found.
void findMohalla(int parameter[], const char L1[], const char L2[], const int num[],
                 const char type[], const int size[], const long long demand[],
                 const int LR[], const int LC[], const char target[]) {
    int idx[20];
    for (int i = 0; i < parameter[0]; i++) idx[i] = i;

    for (int i = 0; i < parameter[0] - 1; i++) {
        for (int j = 0; j < parameter[0] - 1 - i; j++) {
            int a = idx[j], b = idx[j + 1];
            bool bFirst = (L1[b] < L1[a]) ||
                          (L1[b] == L1[a] && L2[b] < L2[a]) ||
                          (L1[b] == L1[a] && L2[b] == L2[a] && num[b] < num[a]);
            if (bFirst) {
                idx[j] = b;
                idx[j + 1] = a;
            }
        }
    }

    char tgt[MAXLINE];
    strCopy(tgt, target);
    toUpperStr(tgt);

    int lo = 0, hi = parameter[0] - 1, cmp = 0, found = -1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int m = idx[mid];
        cmp++;

        char code[7] = {
            L1[m], L2[m], '-',
            (char)('0' + num[m] / 100),
            (char)('0' + (num[m] / 10) % 10),
            (char)('0' + num[m] % 10),
            '\0'
        };

        if (strEq(code, tgt)) {
            found = m;
            break;
        }

        bool less = false;
        for (int i = 0; i < 6; i++) {
            if (code[i] != tgt[i]) {
                less = (code[i] < tgt[i]);
                break;
            }
        }
        if (less) lo = mid + 1;
        else hi = mid - 1;
    }

    if (found != -1) {
        cout << "Found mohalla " << (found + 1) << " (" << tgt << "), " << type[found]
             << ", size " << size[found] << ", demand " << demand[found]
             << ", loc (" << LR[found] << "," << LC[found] << "), comparisons=" << cmp << "\n";
    } else {
        cout << "Mohalla " << tgt << " not found, comparisons=" << cmp << "\n";
    }
}

// Runs the REPORT command (rebuilds Part 1 & Part 4 data, then displays Part 6).
// Inputs: state, ID, parameter[], data arrays. Output: prints Part 6 and sets p6Sig.
void runReportCmd(long long &state, long long ID, int parameter[], char type[], int size[],
                  long long demand[], char L1[], char L2[], int num[], int LR[], int LC[],
                  long long &D, int h[][MAXC], int cellType[][MAXC], int rain[][MAXC],
                  char bMap[][MAXC], int bSinkR[], int bSinkC[], int bCells[],
                  long long bWater[], int &numBasins, long long &p6Sig) {
    long long cM = 0, cNM = 0;

    generateMohallas(state, ID, parameter, type, size, demand, L1, L2, num, LR, LC, D);
    buildValleyMap(state, ID, parameter, h, cellType, rain);
    computeBasins(parameter[5], parameter[6], parameter[8], h, cellType, rain,
                  bMap, bSinkR, bSinkC, bCells, bWater, numBasins, cM, cNM);
    displayPart6(ID, parameter, L1, L2, num, LR, LC, demand,
                 cellType, bMap, numBasins, bWater, p6Sig, true);
}

// Runs the ALL command: displays Parts 0..6 and prints all signatures plus FINAL.
// Inputs: state, ID, parameter[], data arrays, sigs[]. Output: prints all parts and FINAL.
void runAllParts(long long &state, long long ID, int parameter[], char type[], int size[],
                 long long demand[], char L1[], char L2[], int num[], int LR[], int LC[],
                 long long &D, int h[][MAXC], int cellType[][MAXC], int rain[][MAXC],
                 char bMap[][MAXC], int bSinkR[], int bSinkC[], int bCells[],
                 long long bWater[], int &numBasins, long long sigs[]) {
    displayParameters(parameter, sigs[0]);
    generateMohallas(state, ID, parameter, type, size, demand, L1, L2, num, LR, LC, D);
    displayPart1(parameter, type, size, demand, L1, L2, num, LR, LC, D, sigs[1]);
    displayPart2(parameter, D, type, demand, sigs[2]);
    displayPart3(state, ID, parameter, sigs[3]);
    displayPart4(state, ID, parameter, h, cellType, rain, bMap,
                 bSinkR, bSinkC, bCells, bWater, numBasins, sigs[4]);
    displayPart5(state, ID, parameter, sigs[5]);
    displayPart6(ID, parameter, L1, L2, num, LR, LC, demand,
                 cellType, bMap, numBasins, bWater, sigs[6], true);

    long long fin = 0;
    for (int i = 0; i < 7; i++) {
        cout << "P" << i << " SIGNATURE = " << sigs[i] << "\n";
        updateSignature(fin, sigs[i]);
    }
    cout << "FINAL = " << fin << "\n";
}

// Runs the SIGN command: silently computes Parts 0..6 and prints only signatures and FINAL.
// Inputs: state, ID, parameter[], data arrays, sigs[]. Output: prints P0..P6 and FINAL.
void runSignParts(long long &state, long long ID, int parameter[], char type[], int size[],
                  long long demand[], char L1[], char L2[], int num[], int LR[], int LC[],
                  long long &D, int h[][MAXC], int cellType[][MAXC], int rain[][MAXC],
                  char bMap[][MAXC], int bSinkR[], int bSinkC[], int bCells[],
                  long long bWater[], int &numBasins, long long sigs[]) {
    sigPart01(state, ID, parameter, type, size, demand, L1, L2, num, LR, LC, D, sigs[0], sigs[1]);
    sigPart2(parameter, D, type, demand, sigs[2]);
    sigPart3(state, ID, parameter, sigs[3]);
    sigPart4(state, ID, parameter, h, cellType, rain, bMap,
             bSinkR, bSinkC, bCells, bWater, numBasins, sigs[4]);
    sigPart5(state, ID, parameter, sigs[5]);
    displayPart6(ID, parameter, L1, L2, num, LR, LC, demand,
                 cellType, bMap, numBasins, bWater, sigs[6], false);

    long long fin = 0;
    for (int i = 0; i < 7; i++) {
        cout << "P" << i << " SIGNATURE = " << sigs[i] << "\n";
        updateSignature(fin, sigs[i]);
    }
    cout << "FINAL = " << fin << "\n";
}

// Dispatches a single control-room command using switch; returns false on QUIT.
// Inputs: cmd, words, state arrays. Output: bool continue running.
bool handleCommand(int cmd, char w[][MAXLINE], int wc, bool &hasID, long long &ID,
                   long long &state, int parameter[], char type[], int size[],
                   long long demand[], char L1[], char L2[], int num[], int LR[], int LC[],
                   long long &D, int h[][MAXC], int cellType[][MAXC], int rain[][MAXC],
                   char bMap[][MAXC], int bSinkR[], int bSinkC[], int bCells[],
                   long long bWater[], int &numBasins, long long sigs[]) {
    long long v1 = 0, v2 = 0;

    switch (cmd) {
        case 0:
            if (wc < 2) cout << "ERROR: missing value\n";
            else if (!parseNum(w[1], v1)) cout << "ERROR: bad number\n";
            else if (v1 > 999999) cout << "ERROR: ID must be from 0 to 999999\n";
            else {
                ID = v1; hasID = true;
                for (int i = 0; i < 7; i++) sigs[i] = 0;
                CalculateParameters(ID, parameter);
                displayParameters(parameter, sigs[0]);
            }
            break;
        case 1: displayParameters(parameter, sigs[0]); break;
        case 2: generateMohallas(state, ID, parameter, type, size, demand, L1, L2, num, LR, LC, D); displayPart1(parameter, type, size, demand, L1, L2, num, LR, LC, D, sigs[1]); break;
        case 3: generateMohallas(state, ID, parameter, type, size, demand, L1, L2, num, LR, LC, D); displayPart2(parameter, D, type, demand, sigs[2]); break;
        case 4: displayPart3(state, ID, parameter, sigs[3]); break;
        case 5: displayPart4(state, ID, parameter, h, cellType, rain, bMap, bSinkR, bSinkC, bCells, bWater, numBasins, sigs[4]); break;
        case 6: displayPart5(state, ID, parameter, sigs[5]); break;
        case 7: runReportCmd(state, ID, parameter, type, size, demand, L1, L2, num, LR, LC, D, h, cellType, rain, bMap, bSinkR, bSinkC, bCells, bWater, numBasins, sigs[6]); break;
        case 8: if (wc < 2) cout << "ERROR: missing value\n"; else { generateMohallas(state, ID, parameter, type, size, demand, L1, L2, num, LR, LC, D); findMohalla(parameter, L1, L2, num, type, size, demand, LR, LC, w[1]); } break;
        case 9: if (wc < 3) cout << "ERROR: missing value\n"; else if (!parseNum(w[1], v1) || !parseNum(w[2], v2)) cout << "ERROR: bad number\n"; else runTestMap((int)v1, (int)v2, parameter); break;
        case 10: if (wc < 3) cout << "ERROR: missing value\n"; else if (!parseNum(w[1], v1) || !parseNum(w[2], v2)) cout << "ERROR: bad number\n"; else runTestPipes((int)v1, (int)v2); break;
        case 11: runAllParts(state, ID, parameter, type, size, demand, L1, L2, num, LR, LC, D, h, cellType, rain, bMap, bSinkR, bSinkC, bCells, bWater, numBasins, sigs); break;
        case 12: runSignParts(state, ID, parameter, type, size, demand, L1, L2, num, LR, LC, D, h, cellType, rain, bMap, bSinkR, bSinkC, bCells, bWater, numBasins, sigs); break;
        case 13: cout << "Commands: ID n, PARAMS, PEOPLE, SHARE, TANKER, MAP, PIPES, REPORT, FIND code, TESTMAP r c, TESTPIPES n m, ALL, SIGN, HELP, QUIT\n"; break;
        case 14: return false;
    }
    return true;
}
// Main control room loop reading commands until QUIT or EOF.
// Inputs: stdin command lines. Output: runs KAREZ-26 control room.
int main() {
    cout << "KAREZ-26 by MUHAMMAD SHAJEE, CMS ID 617332.\n";

    int parameter[13], size[20], num[20], LR[20], LC[20];
    int h[MAXR][MAXC], cellType[MAXR][MAXC], rain[MAXR][MAXC];
    int bSinkR[MAXR * MAXC], bSinkC[MAXR * MAXC], bCells[MAXR * MAXC], numB = 0;
    char type[20], L1[20], L2[20], bMap[MAXR][MAXC], line[MAXLINE], w[10][MAXLINE];
    long long demand[20], bWater[MAXR * MAXC], sigs[7] = {0}, ID = 0, state = 0, D = 0;
    bool hasID = false;
    const char cmds[15][10] = {
        "ID", "PARAMS", "PEOPLE", "SHARE", "TANKER", "MAP", "PIPES", "REPORT",
        "FIND", "TESTMAP", "TESTPIPES", "ALL", "SIGN", "HELP", "QUIT"
    };

    while (cin.getline(line, MAXLINE)) {
        cout << ">> " << line << "\n";

        int wc = splitWords(line, w);
        if (wc == 0) continue;

        toUpperStr(w[0]);
        int cmd = findCommand(w[0], cmds);

        if (cmd == -1) {
            cout << "ERROR: unknown command\n";
            continue;
        }
        if (cmd != 0 && cmd != 13 && cmd != 14 && !hasID) {
            cout << "ERROR: give ID first\n";
            continue;
        }

        bool keepGoing = handleCommand(cmd, w, wc, hasID, ID, state, parameter, type, size,
                                       demand, L1, L2, num, LR, LC, D, h, cellType, rain,
                                       bMap, bSinkR, bSinkC, bCells, bWater, numB, sigs);
        if (!keepGoing) break;
    }

    return 0;
}

