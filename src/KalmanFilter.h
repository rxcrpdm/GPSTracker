#ifndef KALMANFILTER_H
#define KALMANFILTER_H
#include <Eigen/Dense>


class KalmanFilter 
{
    public:
    KalmanFilter();
    void init(double lat0, double lon0);
    void predict(double dt);
    void update(double lat, double lon);
    double lat() const 
    { 
        return x(0); 
    }
    double lon() const 
    { 
        return x(1); 
    }
    
    
    private:
    KalmanFilter kf;
    Eigen::Vector4d x; // [lat, lon, v_lat, v_lon]
    Eigen::Matrix4d P;
    Eigen::Matrix4d F;
    Eigen::Matrix<double,2,4> H;
    Eigen::Matrix2d R;
    Eigen::Matrix4d Q;
    bool initialized = false;
};
#endif
