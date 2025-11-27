/*
#include <ros/ros.h>
#include <std_msgs/Float64MultiArray.h>
#include <iostream>

int main(int argc, char** argv){
    ros::init(argc, argv, "comandos_node");
    ros::NodeHandle nh;
    ros::Publisher pub = nh.advertise<std_msgs::Float64MultiArray>("/comandos", 10);

    int opcion;
    double var1, var2, var3, tiempo;

    while(ros::ok())
    {
        std::cout << "Escriba el número de opción según el modo de control:" << std::endl;
        std::cout << "Opcion 1: Control de posición x y z" << std::endl;
        std::cout << "Opcion 2: Control de orientaciones roll pitch yaw" << std::endl;
        std::cout << "Opcion 3: Control de velocidades lineales x y z, & tiempo" << std::endl;
        std::cout << "Opcion 4: Control de velocidades angulares roll pitch yaw, & tiempo" << std::endl;
        std::cin >> opcion;

        switch(opcion){
            case 1:
                std::cout << "Ingrese los incrementos de posición en x y z:" << std::endl;
                std::cout << "Ingrese como cuarto parámetro 0" << std::endl;
                break;
            case 2:
                std::cout << "Ingrese los incrementos de orientacion en roll pitch yaw." << std::endl;
                std::cout << "Ingrese como cuarto parámetro 0" << std::endl;
                break;
            case 3:
                std::cout << "Ingrese las velocidades lineales vx vy vz & el tiempo" << std::endl;
                break;
            default:
                std::cout << "Ingrese las velocidades angulares roll pitch yaw & el tiempo" << std::endl;
        }

        std::cin >> var1 >> var2 >> var3 >> tiempo;

        //Creando mensaje
        std_msgs::Float64MultiArray msg;
        msg.data.resize(5);
        msg.data[0] = opcion;  // opción como número entero
        msg.data[1] = var1;
        msg.data[2] = var2;
        msg.data[3] = var3;
        msg.data[4] = tiempo;

        //Publicando
        pub.publish(msg);
        ros::spinOnce();
    }
    return 0;
}
    */

#include <ros/ros.h>
#include <std_msgs/Float64MultiArray.h>
#include <iostream>

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sstream>

int main(int argc, char** argv){
    ros::init(argc, argv, "comandos_node");
    ros::NodeHandle nh;
    ros::Publisher pub = nh.advertise<std_msgs::Float64MultiArray>("/comandos", 10);

    // ************Crear socket servidor en puerto 5000**************************
    
    // Creando el socket servidor
    // AF_INET: IPv4 protocol, SOCK_STREAM: TCP socket
    int srvSocket = socket(AF_INET, SOCK_STREAM, 0);
    
    // Definiendo la dirección del servidor
    sockaddr_in srvAdress{};
    srvAdress.sin_family = AF_INET;
    srvAdress.sin_addr.s_addr = INADDR_ANY; // escuchar todas las IP's disponibles
    srvAdress.sin_port = htons(5000); // convierte el # del puerto al 'network byte order'

    //Enlazar el socket al adr
    bind(srvSocket, (struct sockaddr*)&srvAdress, sizeof(srvAdress));
    
    //Esperar por conexiones entrantes
    listen(srvSocket, 1);
    ROS_INFO("Esperando conexión en puerto 5000...");

    //Aceptar conexion de un cliente
    int clientSocket = accept(srvSocket, nullptr, nullptr);
    ROS_INFO("Cliente conectado!");

    char buffer[256];
    while(ros::ok()){
        int n = read(clientSocket, buffer, 255);
        if(n <= 0) continue;
        buffer[n] = '\0';

        // Parsear datos recibidos: opcion var1 var2 var3 tiempo
        std::istringstream iss(buffer);
        int opcion; double var1, var2, var3, tiempo;
        iss >> opcion >> var1 >> var2 >> var3 >> tiempo;

        std_msgs::Float64MultiArray msg;
        msg.data.resize(5);
        msg.data[0] = opcion; //opcion como numero entero
        msg.data[1] = var1;
        msg.data[2] = var2;
        msg.data[3] = var3;
        msg.data[4] = tiempo;

        //Publicando
        pub.publish(msg);
        ros::spinOnce();
    }

    close(clientSocket);
    close(srvSocket);
    return 0;
}
