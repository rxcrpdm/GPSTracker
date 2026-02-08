#include "kalmanfilter.h"


KalmanFilter::KalmanFilter() 
{
    x.setZero();
    P = Eigen::Matrix4d::Identity() * 10;
    H << 1,0,0,0, 0,1,0,0;
    R = Eigen::Matrix2d::Identity() * 5e-6;
    Q = Eigen::Matrix4d::Identity() * 1e-7;
}


void KalmanFilter::init(double lat0, double lon0) 
{
    x << lat0, lon0, 0, 0;
    initialized = true;
}


void KalmanFilter::predict(double dt) 
{
    if (!initialized) 
    {
        return;
    }
    F << 1,0,dt,0,
    0,1,0,dt,
    0,0,1,0,
    0,0,0,1;
    x = F * x;
    P = F * P * F.transpose() + Q;
}


void KalmanFilter::update(double lat, double lon) 
{
    if (!initialized) 
    {
        init(lat, lon);
    }


    Eigen::Vector2d z(lat, lon);
    Eigen::Vector2d y = z - H * x;
    Eigen::Matrix2d S = H * P * H.transpose() + R;
    Eigen::Matrix<double,4,2> K = P * H.transpose() * S.inverse();
    x = x + K * y;
    P = (Eigen::Matrix4d::Identity() - K * H) * P;
}
