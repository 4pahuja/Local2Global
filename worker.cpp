# define M_PI           3.14159265358979323846
#include "ros/ros.h"
#include <cstdlib>
#include <robot_localization/navsat_transform.h>
#include <cmath>
#include <tf2/LinearMath/Transform.h>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2/impl/utils.h>
double latA=0,latB=0,lonA=0,lonB=0;
geometry_msgs::Quaternion quat;
int count =0;
geometry_msgs::Quaternion quaternion_from_rpy(double roll, double pitch, double yaw)
{
  tf2::Quaternion quaternion_tf2;
  quaternion_tf2.setRPY(roll, pitch, yaw);
  geometry_msgs::Quaternion quaternion = tf2::toMsg(quaternion_tf2);
  return quaternion;
}
geometry_msgs::Quaternion heading(double lA,double loA,double lB,double loB)
{
    lA= (M_PI/180)*lA;
    lB= (M_PI/180)*lB;
    loA= (M_PI/180)*loA;
    loB= (M_PI/180)*loB;
    double dphi = log(tan(lB/2 + M_PI)/tan(lA/2 + M_PI/4));
    double dlon = abs(loA-loB);
    if (dlon > M_PI) dlon = fmod(dlon,180);
    double bearing = atan2(dlon,dphi) + M_PI - M_PI/2;//convert to 0-360 and from North facing to ENU
    
    ROS_INFO("bearing: %f",bearing);
    geometry_msgs::Quaternion quat = quaternion_from_rpy(0,0,bearing);
    return quat;
}
void SUBSCRIBE_CALLBACK_FUNCTION (const sensor_msgs::NavSatFix::ConstPtr& msg);
    

    int main (int argc, char **argv)
    {

        ros::init(argc, argv, "worker");
        ros::NodeHandle n;
        ros::ServiceClient client = n.serviceClient<robot_localization::SetDatum>("datum"); //create the client

        

        ros::Subscriber sub = n.subscribe("ublox/fix",1000,SUBSCRIBE_CALLBACK_FUNCTION); //subscribing

        ros::spin();

        return 0;

    }

    void SUBSCRIBE_CALLBACK_FUNCTION (const sensor_msgs::NavSatFix::ConstPtr& msg)
    {
        ROS_INFO("Hello, count: %d", count);
        ++count;
        
        
        if(count ==1){
            latA=msg->latitude;
            lonA=msg->longitude;
        }
        if(count ==13){
            latB=msg->latitude;
            lonB=msg->longitude;
            quat=heading(latA,lonA,latB,lonB);
        }
        if(count==14){
            ROS_INFO("%f %f %f %f", quat.x,quat.y,quat.z,quat.w);
            robot_localization::SetDatum srv;
            srv.request.geo_pose.position.latitude= msg->latitude;
            srv.request.geo_pose.position.longitude = msg->longitude;
            srv.request.geo_pose.position.altitude = msg->altitude;
            srv.request.geo_pose.orientation.x=quat.x;
            srv.request.geo_pose.orientation.y=quat.y;
            srv.request.geo_pose.orientation.z=quat.z;
            srv.request.geo_pose.orientation.w=quat.w;        
           if (ros::service::call("datum", srv)){
               ROS_INFO("success");
           }
           else ROS_INFO("failure");
        }   
    }
