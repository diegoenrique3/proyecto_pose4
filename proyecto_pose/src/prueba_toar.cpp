#include <ros/ros.h>
#include <std_msgs/String.h>
#include <geometry_msgs/Twist.h>

// Callback para /toar/test
void testCallback(const std_msgs::String::ConstPtr& msg)
{
    ROS_INFO_STREAM("[/toar/test] Mensaje recibido: " << msg->data);
}

// Callback para /toar/velocity
void velocityCallback(const geometry_msgs::Twist::ConstPtr& msg)
{
    ROS_INFO_STREAM("[/toar/velocity] Velocidad recibida: "
                    << "linear=(" << msg->linear.x << ", "
                                   << msg->linear.y << ", "
                                   << msg->linear.z << ") "
                    << "angular=(" << msg->angular.x << ", "
                                   << msg->angular.y << ", "
                                   << msg->angular.z << ")");
}

int main(int argc, char** argv)
{
    ros::init(argc, argv, "suscriptor_toar");
    ros::NodeHandle nh;

    // Suscribirse a los tópicos (aunque no existan aún)
    ros::Subscriber sub_test = nh.subscribe("/toar/test", 10, testCallback);
    ros::Subscriber sub_velocity = nh.subscribe("/toar/velocity", 10, velocityCallback);

    ROS_INFO("Nodo suscriptor listo. Esperando mensajes en /toar/test y /toar/velocity...");

    // Procesa callbacks continuamente
    ros::spin();

    return 0;
}