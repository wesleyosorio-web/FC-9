#include <iostream>
#include <vector>
#include <cmath>
#include <complex>
#include <fstream>
using namespace std;

int main (){
    const double n_puntos = 128;
    double paso = 2*M_PI / n_puntos;

    vector <double> x_value(n_puntos);
    vector <complex <double>> y_value(n_puntos);

    ofstream sin_data ("sen(x)de0a2pi.txt");

    for (int i = 0; i < n_puntos; i++){
        x_value[i] = i * paso;
        y_value[i] = sin(x_value[i]);
        sin_data << x_value[i] << " " << y_value[i].real() << endl;
    }

    vector <vector <complex <double>>> W(n_puntos, vector<complex<double>>(n_puntos));
    complex<double> n_i(0.0, 1.0);

    for (int k = 0; k < n_puntos; k++) {
        for (int n = 0; n < n_puntos; n++) {

            double kd = static_cast<double>(k);
            double nd = static_cast<double>(n);

            W[k][n] = exp(-2.0 * M_PI * n_i * kd * nd / n_puntos);
        }
    }
    
    vector <complex <double>> fourier(n_puntos);

    ofstream fourier_cpp ("fouriercpp.txt");

    for (int n = 0; n < n_puntos; n++){
        for (int j = 0; j < n_puntos; j++){
            fourier[n] += W[n][j] * y_value[j]; 
        }
        fourier_cpp << fourier[n].real() << " " << fourier[n].imag() << endl;
    }


}