#include <stdio.h>
#include <iostream>
#include <iomanip>
#include <time.h>
#include <cstdlib>
#include <fstream>
#include <omp.h>
#include <math.h>

using namespace std;

#define SYSTEMTIME clock_t



void InitMatrices(int n, double* &pha, double* &phb, double* &phc) {
    pha = (double*)malloc((n * n) * sizeof(double));
    phb = (double*)malloc((n * n) * sizeof(double));
    phc = (double*)malloc((n * n) * sizeof(double)); 

    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            pha[i*n + j] = 1.0;

    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            phb[i*n + j] = (double)(i + 1);

    for(int i = 0; i < n; i++)
        for(int j = 0; j < n; j++)
            phc[i*n + j] = 0.0;
}

double OnMult_OMP_V1(int m_ar, int m_br) {
    double Time1, Time2;
    
    double temp;
    int i, j, k;

    double *pha, *phb, *phc;

    InitMatrices(m_ar, pha, phb, phc);

    Time1 = omp_get_wtime();
    omp_set_num_threads(4);
    #pragma omp parallel for 
    for (int i=0; i<m_ar; i++) 
    {
        for(j = 0; j < m_br; j++)
        {
            temp = 0;
            for(k = 0; k < m_ar; k++)
            {    
                temp += pha[i*m_ar + k] * phb[k*m_br + j];
            }
            phc[i*m_ar + j] = temp;
        }
    }

    Time2 = omp_get_wtime();

    cout << "Result matrix: " << endl;
    for(i = 0; i < 1; i++)
    {
        for(j = 0; j < min(10, m_br); j++)
            cout << phc[j] << " ";
    }
    cout << endl;

    free(pha);
    free(phb);
    free(phc);
    
    return (Time2 - Time1);
}

double OnMult_OMP_V2(int m_ar, int m_br) {
    double Time1, Time2;

    double temp;
    int i, j, k;

    double *pha, *phb, *phc;

    InitMatrices(m_ar, pha, phb, phc);

    Time1 = omp_get_wtime();
    omp_set_num_threads(4);
    #pragma omp parallel
    for (int i=0; i< m_ar; i++) {
        for (int j=0; j< m_ar; j++) {
            temp = 0;
            #pragma omp for
            for(k = 0; k < m_ar; k++) {
                temp += pha[i*m_ar + k] * phb[k*m_br + j];
            }
            phc[i*m_ar + j] = temp;
        }
    }

    Time2 = omp_get_wtime();

    cout << "Result matrix: " << endl;
    for(i = 0; i < 1; i++)
    {
        for(j = 0; j < min(10, m_br); j++)
            cout << phc[j] << " ";
    }
    cout << endl;

    free(pha);
    free(phb);
    free(phc);
    
    return (Time2 - Time1);
}
 
double OnMult(int m_ar, int m_br) 
{
    SYSTEMTIME Time1, Time2;
    
    char st[100];
    double temp;
    int i, j, k;

    double *pha, *phb, *phc;

    InitMatrices(m_ar, pha, phb, phc);

    Time1 = clock();

    for(i = 0; i < m_ar; i++)
    {
        for(j = 0; j < m_br; j++)
        {
            temp = 0;
            for(k = 0; k < m_ar; k++)
            {    
                temp += pha[i*m_ar + k] * phb[k*m_br + j];
            }
            phc[i*m_ar + j] = temp;
        }
    }

    Time2 = clock();
    double time = (double)(Time2 - Time1) / CLOCKS_PER_SEC;
    snprintf(st, sizeof(st), "Time: %3.3f seconds\n", time);
    cout << st;

    cout << "Result matrix: " << endl;
    for(i = 0; i < 1; i++)
    {
        for(j = 0; j < min(10, m_br); j++)
            cout << phc[j] << " ";
    }
    cout << endl;

    free(pha);
    free(phb);
    free(phc);

    return time;
}


// Line-by-line matrix multiplication
double OnMultLine(int m_ar, int m_br)
{
    SYSTEMTIME Time1, Time2;

    double *pha, *phb, *phc;
    InitMatrices(m_ar, pha, phb, phc);

    char st[100];
    Time1 = clock();

    for (int i = 0; i < m_ar; i++) {
        for (int j = 0; j < m_ar; j++) {
            for (int k = 0; k < m_br; k++) {
                phc[i*m_ar + k] += pha[i * m_ar + k] * phb[j*m_br + k];
            }
        }
    }

    Time2 = clock();
    double time = (double)(Time2 - Time1) / CLOCKS_PER_SEC;
    snprintf(st, sizeof(st), "Time: %3.3f seconds\n", time);
    cout << st;

    cout << "Result matrix: " << endl;
    for(int i = 0; i < 1; i++)
    {
        for(int j = 0; j < min(10, m_br); j++)
            cout << phc[j] << " ";
    }
    cout << endl;

    free(pha);
    free(phb);
    free(phc);

    return time;

}

double OnMultLine_OMP_Base(int n) {
    double Time1, Time2;
    double *pha, *phb, *phc;
    InitMatrices(n, pha, phb, phc);

    Time1 = omp_get_wtime();

    omp_set_num_threads(4);
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            for (int j = 0; j < n; j++) {
                phc[i*n + j] += pha[i*n + k] * phb[k*n + j];
            }
        }
    }

    Time2 = omp_get_wtime();

    cout << "Result matrix: " << endl;
    for(int i = 0; i < 1; i++)
    {
        for(int j = 0; j < min(10, n); j++)
            cout << phc[j] << " ";
    }
    cout << endl;

    free(pha); 
    free(phb); 
    free(phc);

    return (Time2 - Time1);
}

double OnMultLine_OMP_Base_2(int n) {
    double Time1, Time2;
    double *pha, *phb, *phc;
    InitMatrices(n, pha, phb, phc);

    Time1 = omp_get_wtime();

    omp_set_num_threads(4);
    #pragma omp parallel
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            #pragma omp for
            for (int j = 0; j < n; j++) {
                phc[i*n + j] += pha[i*n + k] * phb[k*n + j];
            }
        }
    }

    Time2 = omp_get_wtime();

    cout << "Result matrix: " << endl;
    for(int i = 0; i < 1; i++)
    {
        for(int j = 0; j < min(10, n); j++)
            cout << phc[j] << " ";
    }
    cout << endl;

    free(pha); 
    free(phb); 
    free(phc);

    return (Time2 - Time1);
}

double OnMultLine_OMP_Collapse(int n) {
    double Time1, Time2;
    double *pha, *phb, *phc;
    InitMatrices(n, pha, phb, phc);

    Time1 = omp_get_wtime();

    #pragma omp parallel for collapse(2)
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            for (int j = 0; j < n; j++) {
                phc[i*n + j] += pha[i*n + k] * phb[k*n + j];
            }
        }
    }

    Time2 = omp_get_wtime();

    free(pha); 
    free(phb); 
    free(phc);

    return (Time2 - Time1);
}

double OnMultLine_OMP_SIMD(int n) {
    double Time1, Time2;
    double *pha, *phb, *phc;
    InitMatrices(n, pha, phb, phc);

    Time1 = omp_get_wtime();

    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            #pragma omp simd
            for (int j = 0; j < n; j++) {
                phc[i*n + j] += pha[i*n + k] * phb[k*n + j];
            }
        }
    }

    Time2 = omp_get_wtime();

    free(pha); 
    free(phb); 
    free(phc);

    return (Time2 - Time1);
}

// Block matrix multiplication
void OnMultBlock(int m_ar, int m_br, int bkSize, ofstream& out)
{
    SYSTEMTIME Time1, Time2;
    char st[100];
    int i, j, k, l, m;

    double *pha, *phb, *phc;

    InitMatrices(m_ar, pha, phb, phc);

    Time1 = clock();

    for (i = 0; i < m_ar; i += bkSize) {
        for (j = 0; j < m_br; j+= bkSize) {     // This for can be parall in the next part
            for (k = 0; k < bkSize; k++) {      
                for (l = 0; l < bkSize; l++) {
                    for (m = 0; m < bkSize; m++) {
                        phc[(i+k) * m_ar + i + m] += pha[(i+k) * m_ar + j + l] * phb[(j+l) * m_ar + (i+m)];
                    }
                }
            }
        }
    }

    Time2 = clock();
    snprintf(st, sizeof(st), "%3.3f",
         (double)(Time2 - Time1) / CLOCKS_PER_SEC);
    
    out << m_ar << ',' << bkSize <<  ',' << st << ',' << 2 * pow(m_ar, 3) / (stof(st) * pow(10, 9)) << endl;

    free(pha);
    free(phb);
    free(phc);
}


int main(int argc, char *argv[])
{
    int lin, col, blockSize;
    int op;

    if (argc == 2) {
        int lin = std::stoi(argv[1]);

        OnMult(lin,lin);
        return 0;
    }

    // Used for individual perfs
    if (argc == 3) {
        int lin = std::stoi(argv[1]);
        int blockSize = std::stoi(argv[2]);

        OnMultLine(lin,blockSize);
        return 0;
    }

    do {
        cout << endl << "1. Multiplication" << endl;
        cout << "2. Line Multiplication" << endl;
        cout << "3. Block Multiplication" << endl;
        cout << "4. OMP Normal Multiplication" << endl;
        cout << "5. OMP Line Multiplication" << endl;
        cout << "0. Exit" << endl;
        cout << "Selection?: ";
        cin >> op;

        if (op == 0)
            break;

        cout << "Dimensions: lins=cols ? ";
        cin >> lin;
        col = lin;

        switch (op) {
            case 1: {
                ofstream out("../doc/csv/mult_results.csv");
                for (int i = 1024; i <= 3072; i+= 512) {
                    cout << "ran" << endl;
                    out << OnMult(i,i) << ',' << i << endl;
                }
                out.close();
                break;
            }
            case 2: {
                ofstream out("../doc/csv/mult_line_results.csv");
                for (int i = 1024; i <= 3072; i+= 512) {
                    cout << "ran" << endl;
                    out << OnMultLine(i,i) << ',' << i << endl;
                }
                out.close();
                break;
            }
            case 3: {
                ofstream out("../doc/blockresult.csv");
                for (int i = 4096; i <= 10240; i += 2048) {
                    for (int j = 128; j <= 1024; j *= 2) {
                        cout << "Running for n=" << i << " and bs=" << j << endl;
                        OnMultBlock(i, i, j, out);
                        out.flush();
                    } 
                }
                out.close();
                op = 0;
                break;
            }
            case 4: {
                ofstream out("../doc/csv/parallel_mult.csv");
                double timeV1, timeV2;
                for (int i = 1024; i <= 3072; i += 512) {
                    timeV1 = OnMult_OMP_V1(i, i);
                    timeV2 = OnMult_OMP_V2(i, i);
                    out << i << ',' << timeV1 << ',' << timeV2 << '\n';
                    out.flush();
                }
                out.close();
                break;
            }
            case 5: {
                int size = 8192;

                int threads[] = {1, 4, 8, 12, 16, 20, 24}; 
                
                ofstream out("../doc/csv/omp_results_line.csv");
                out << "Threads,BaseTime,CollapseTime,SIMDTime\n";
                
                
                for (int i = 0; i < 7; i++) {
                    int t = threads[i];
                    
                    omp_set_num_threads(t); 
                    
                    cout << "Testing with " << t << " threads" << endl;
                    
                    double timeBase = OnMultLine_OMP_Base(size);
                    double timeCollapse = OnMultLine_OMP_Collapse(size);
                    double timeSIMD = OnMultLine_OMP_SIMD(size);
                                        
                    out << t << "," << timeBase << "," << timeCollapse << "," << timeSIMD << "\n";
                    out.flush();
                }
                
                out.close();
                cout << "All tests complete" << endl;
                op = 0;
                break;
            }
            case 6: {
                ofstream out("../doc/csv/omp_results_base_line.csv");
                out << "matrix_size,time1,time2\n";

                for (int i = 1024; i <= 3072; i += 512) {
                    double time1 = OnMultLine_OMP_Base(i);
                    double time2 = OnMultLine_OMP_Base_2(i);

                    out << i << ',' << time1 << ',' << time2 << endl;
                    out.flush();
                }

                out.close();
            }
        }

    } while (op != 0);

    return 0;
}