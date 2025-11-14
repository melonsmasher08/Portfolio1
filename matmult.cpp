#include <iostream>
#include <cmath>
#include <vector>
#include <limits>
#include <iomanip>

using namespace std;

using vec1D = vector<double>;
using vec2D = vector<vec1D>;

inline void clear2D (vec2D & vec)
{
    for (auto & row : vec)
    {
        row.clear();
    }
    vec.clear();

    return;
}

void multiply(const vec2D & A, const vec2D & B, vec2D & C)
{
    if (A[0].size()==B.size())
    {
        clear2D(C);

        C.resize(A.size());
        for (vec2D::size_type row = 0; row < C.size(); ++row)
        {
            C[row].resize(B[0].size());
            for (vec1D::size_type col = 0; col != C[row].size(); ++col)
            {
                C[row][col] = 0.0;
                for (vec2D::size_type k = 0; k != B.size(); ++k)
                {
                    C[row][col] += A[row][k] * B[k][col];
                }
            }
        }
        
    }
    return;
}
    
void display_mat(const vec2D & mat)
{
    const short width = 6; 

    for (const auto & row : mat)
    {
        for(auto val : row)
        {
            cout << setw(width) << (val) << " ";
        }
        cout << '\n';
    }

    return;
}


int main (void)
{
    vec2D A, B, C;
    short col_A = 0, col_B = 0, row_A = 0, row_B = 0;
    char x;
    

    cout << "\tWelcome to the Matrix Multiplying Program!!!\t\n";
    bool yes_inpt;
    do
    {
        yes_inpt = true;
        cout << "Please enter the size of your first matrix "
            << "(rows and columns): ";
        cin >> row_A >> x >>  col_A;

        if(cin.fail() || (x != 'x' && x != 'X'))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            row_A = col_A = 0;
            yes_inpt = false;
        }
        else
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (row_A >= 40)
            {
                cout << "\nI'm sorry, that matrix is too tall "
                     << "for this program... please reduce the height\n";
                row_A = col_A = 0;
                yes_inpt = false;
                
            }
            else if(col_A >= 50)
            {
                cout << "\nI'm sorry, that matrix is too broad "
                     << "for this program... please reduce the width\n";
                row_A = col_A = 0;
                yes_inpt = false;
            }
            else if (row_A == 0 || col_A == 0)
            {
                yes_inpt = false;
            }

        }
    } while (!yes_inpt);

    cout << "\nThank you, now enter your matrix (row by row):\n\n";

    A.resize(row_A);
    for(short r = 0; r < row_A; ++r)
    {
        A[r].resize(col_A);
        for(short c = 0; c < col_A; ++c)
        {
            cin >> A[r][c];
        }
    }
    cout << "\nNow for the second matrix...\n\n";

    do
    {
        yes_inpt = true;
        cout << "Please enter the size of your second matrix "
             << "(rows and columns): ";
        cin >> row_B >> x >> col_B;

        if(cin.fail() || (x != 'x' && x != 'X'))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            row_B = col_B = 0;
            yes_inpt = false;
        }
        else
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (row_B >= 40)
            {
                cout << "\nI'm sorry, that matrix is too tall "
                     << "for this program... please reduce the height\n";
                row_B = col_B = 0;
                yes_inpt = false;
                
            }
            else if(col_B >= 50)
            {
                cout << "\nI'm sorry, that matrix is too broad "
                     << "for this program... please reduce the width\n";
                row_B = col_B = 0;
                yes_inpt = false;
            }
            else if (row_B == 0 || col_B == 0)
            {
                yes_inpt = false;
            }
        }
    } while (!yes_inpt);

    cout << "\nThank you, now enter your matrinx (row by row):\n\n";

    B.resize(row_B);
    for(short r = 0; r < row_B; ++r)
    {
        B[r].resize(col_B);
        for(short c = 0; c < col_B; ++c)
        {
            cin >> B[r][c];
        }
    }
    
    cout << "\nThank you...cheking multiplication validities...\n\n";

    bool can_multAA = (col_A == row_A);
    bool can_multBB = (col_B == row_B);
    bool can_multBA = (col_B == row_A);
    bool can_multAB = (col_A == row_B);

    if(can_multBA)
    {
        cout << "Your second matrix can be multiplied "
             << "by your first matrix.\n";
    }
    if(can_multBB)
    {
        cout << "Your second matrix can be multiplied "
             << "by your first matrix.\n";
    }
    if(can_multAA)
    {
        cout << "Your second matrix can be multiplied "
             << "by your first matrix.\n";
    }
    if(can_multAB)
    {
        cout << "Your second matrix can be multiplied "
             << "by your first matrix.\n";
    }
    if(!!can_multAA && !can_multAB && !can_multBA && !can_multBB)
    {
        cout << "No other orderings are valid...\n";
        cout << '\n';
    }

    if(can_multBA)
    {
        multiply(B, A, C);

        cout << "When multiplying your " << row_B << 'x' << col_B 
             << " by your " << row_A << 'x'<< col_A << ", you get the "
             << row_B << 'x' << col_A << ":\n\n";

        display_mat(C);
    }
    else
    {
        cout << "Sorry, matrices are incompatible for multiplication. "
             << "in the order requested.\n";
    }

    cout << "The operation is complete.\n\n"
         << "Thank you for using MMP!! \n"
         << "As Neo once said: \"I know Kung Fu.\"\n"
         << "But now... you know matrix multiplication.\n"
         << "Goodbye, Operator. Logging out of the Matrix...\n"
         << "\n\"The Matrix is everywhere...\" — Morpheus\n";


    return 0;
}


