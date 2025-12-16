#include<iostream>
#include<vector>
#include<ctime>
#include<cstdlib> 
using namespace std;

int32_t getYourWay() {
    cout << "Input your way from 1 to 2 (1 - your functions will be filled randomly, 2 - you will fill 'em on your own): ";
    int32_t way;
    cin >> way;
    if (cin.fail()) {
        throw "Input the correct value plz";
    }
    return way;
}

int32_t getQuantityOfFuncsEls() {
    int32_t sizeFuncs;
    cout << "Input quantity of your funcs X(P) and Y(Q) elements: ";
    cin >> sizeFuncs;
    if (cin.fail()) {
        throw "Input the correct value plz";
    }
    return sizeFuncs;
}

void inputYourFuncs(double* X, double* Y, int32_t sizeFuncs) {
    cout << "Input " << sizeFuncs << " elements of your function X(P): \n";
    int32_t sizeX = 0;
    for (sizeX; sizeX < sizeFuncs; ++sizeX) {
        cin >> X[sizeX];
        if (cin.fail()) {
            throw "Input the correct value plz";
        }
    }
    /*if (sizeX != sizeFuncs) {
        throw "You have input incorrect quantity of elements while filling your function X(P). Try again";
    }*/
    cout << "Input " << sizeFuncs << " elements of your function Y(Q): \n";
    int32_t sizeY = 0;
    for (sizeY; sizeY < sizeFuncs; ++sizeY) {
        cin >> Y[sizeY];
        if (cin.fail()) {
            throw "Input the correct value plz";
        }
    }
    /*if (sizeY != sizeFuncs) {
        throw "You have input incorrect quantity of elements while filling your function Y(Q). Try again";
    }*/
}

void getCauchyMatrix(vector<vector<double>>& arrC, int sizeFuncs, double* X, double* Y) {
    for (int32_t i = 0; i < sizeFuncs; ++i) {
        for (int32_t j = 0; j < sizeFuncs; ++j) {
            if (X[i] == Y[j]) {
                cout << "Division by zero detected at (" << i << "," << j << ").\n";
                arrC[i][j] = 0; // защита от деления на ноль
            }
            else {
                arrC[i][j] = 1.0 / (X[i] - Y[j]);
            }
        }
    }
}

void OutputArr(vector<vector<double>> arrC, int sizeFuncs) {
    cout << "Your array elements:\n";
    for (int32_t i = 0; i < sizeFuncs; ++i) {
        for (int32_t j = 0; j < sizeFuncs; ++j) {
            cout << arrC[i][j] << ", ";
        }
        cout << endl;
    }
}

void randomOutput(double* X, int sizeFuncs) {
    srand(static_cast<unsigned>(time(nullptr)));
    int32_t a, b;
    cout << "Input borders of interval (a b): ";
    cin >> a >> b;
    if (cin.fail()) {
        throw "Input the correct value plz";
    }
    if (a > b) {
        throw "Left border is greater than right border\n";
     
    }
    for (int32_t i = 0; i < sizeFuncs; ++i) {
        X[i] = a + rand() % (b - a + 1);
    }
}

void funcSwitchcase(double* X, double* Y, int32_t sizeFuncs, int32_t way) {
    switch (way) {
    case 1:
        cout << "Your funcs, which were filled randomly:\n";
        cout << "Func X(P): ";
        randomOutput(X, sizeFuncs);
        for (int32_t i = 0; i < sizeFuncs; ++i) cout << X[i] << " ";
        cout << endl;
        cout << "Func Y(Q): ";
        randomOutput(Y, sizeFuncs);
        for (int32_t i = 0; i < sizeFuncs; ++i) cout << Y[i] << " ";
        cout << endl;
        break;
    case 2:
        inputYourFuncs(X, Y, sizeFuncs);
        break;
    default:
        cout << "Invalid input\n";
        exit(1);
    }
}

int main() {
    try {
        int sizeFuncs = getQuantityOfFuncsEls();

        vector<vector<double>> arrC(sizeFuncs, vector<double>(sizeFuncs));

        double* X = new double[sizeFuncs];
        double* Y = new double[sizeFuncs];

        int way = getYourWay();
        funcSwitchcase(X, Y, sizeFuncs, way);

        getCauchyMatrix(arrC, sizeFuncs, X, Y);
        OutputArr(arrC, sizeFuncs);

        delete[] X;
        delete[] Y;
    }
    catch (const char* msg) {
        cout << "Exception detected: " << msg;
    }
    return 0;
}
