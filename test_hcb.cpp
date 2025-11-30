#include <iostream>
using namespace std;

// Updated function prototype (match EXACT spelling)
void hcbcontroler(float sensor_in, float target,
                  float kp, float ki, float kd,
                  float *control_out);

int main() {

    float out = 0;

    hcbcontroler(2.0, 5.0, 0.8, 0.1, 0.05, &out);

    cout << "Control Output = " << out << endl;

    return 0;
}
