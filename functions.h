#define MAX_TRAINS 10
typedef struct {
    int num;
    char punkt_otb[30];
    int h_otb, m_otb;
    char punkt_prib[30];
    int h_prib, m_prib;
} Train;
int readfile(const char* fname, Train trains[], int max_n);
Train input_train(void);
void print_train(Train t);
int check(Train t);
int writefile(const char* fname, Train trains[], int n);
