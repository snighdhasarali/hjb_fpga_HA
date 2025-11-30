// Mark this function as TOP for Vitis HLS
#define TOP __attribute__((top))

TOP
void hcbcontroler(float sensor_in, float target,
                  float kp, float ki, float kd,
                  float *control_out)
{
    float error = target - sensor_in;

    // Simple P + I + D (dummy integral/derivative)
    float P = kp * error;
    float I = ki * error;
    float D = kd * error;

    *control_out = P + I + D;
}

