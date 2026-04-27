#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "std_msgs/msg/int32.hpp"
#include "std_msgs/msg/float32.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"
#include <iostream>
#include <memory>
#include <thread>

struct Flag {
    bool depth_flag = false;
    bool toner = false;
    bool QV = false;
    bool outbound = false;
    float zAxis;
    float depth;
    bool alternate = false;
    int choice = 0;
    int status = 0;
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    auto node = rclcpp::Node::make_shared("command_publisher");
    auto manual_publisher = node->create_publisher<std_msgs::msg::String>("command", 10);

    auto choice = std::make_shared<std_msgs::msg::String>();
    auto message = std::make_shared<std_msgs::msg::String>();
    auto int_message = std::make_shared<std_msgs::msg::Int32>();

    //Initialise Flag
    Flag flag;

    // Define the depth callback function
    auto depth_callback = [&flag](const std_msgs::msg::Float32::SharedPtr msg) -> void {
        flag.depth = msg->data;
    };
    // Create the subscription
    auto depth_subscriber = node->create_subscription<std_msgs::msg::Float32>("average_depth", 10, depth_callback);

    // Define the rgb callback function
    auto rgb_callback = [&flag](const std_msgs::msg::String::SharedPtr msg) -> void {
        if (msg->data == "Red") {
            flag.toner = true;
            flag.QV = false;
            flag.outbound = false;
        }
        else if (msg->data == "Blue") {
            flag.QV = true;
            flag.outbound = false;
            flag.toner = false;
        }
        else if (msg->data == "Brown") {
            flag.outbound = true;
            flag.QV = false;
            flag.toner = false;
        }
        else {
            flag.QV = false;
            flag.toner = false;
            flag.outbound = false;
        }
    };

    // Create the subscription
    auto rgb_subscriber = node->create_subscription<std_msgs::msg::String>("rgb", 10, rgb_callback);

    // Define the feedback callback function
    auto feedback_callback = [&flag](const std_msgs::msg::String::SharedPtr msg) -> void {
        if (msg->data == "Ready") {
            flag.status = 1;
        }
        else if (msg->data == "Wait") {
            flag.status = 2;
        }
        else if (msg->data == "Fail") {
            flag.status = -1;
        }
    };

    // Create the subscription
    auto feedback_subscriber = node->create_subscription<std_msgs::msg::String>("feedback", 10, feedback_callback);

    while (rclcpp::ok()) {
        std::cout << "Enter command to publish: " << std::endl;
        std::cout << "1.) Start Point" << std::endl;
        std::cout << "2.) Scan for Product" << std::endl;
        std::cout << "3.) Attach Product" << std::endl;
        std::cout << "4.) Outbound Lane" << std::endl;
        std::cout << "5.) Scan for Outbound Box" << std::endl;
        std::cout << "6.) Release Product" << std::endl;
        std::cout << "7.) highSuction" << std::endl;
        std::cout << "8.) lowSuction" << std::endl;
        std::cout << "9.) leaveListen" << std::endl;
        std::cout << "10.) Automation" << std::endl;
        std::cin >> message->data;

        // Spin once to handle callbacks
        rclcpp::spin_some(node);

        //Transform string to int
        int command = std::stoi(message->data);

        if (command == 1) {
            RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                    std::this_thread::sleep_for(std::chrono::milliseconds(5000));
                }
            }
            else {
                printf("Something went wrong.\n");
            }
        }
        else if (command == 2) {
            std::cout << "1.) Product 1: QV Cream" << std::endl;
            std::cout << "2.) Product 2: Toner" << std::endl;
            std::cin >> message->data;
            flag.choice = std::stoi(message->data);
            flag.QV = false;
            flag.toner = false;
            flag.outbound = false;

            // Spin once to handle callbacks
            rclcpp::spin_some(node);

            //Scan for Product
            if (flag.choice == 1) {
                while (flag.QV == false) {
                    std::cout << "QV product not detected." << std::endl;
                    if (flag.alternate == true) {
                        message->data = "2";
                        RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
                        manual_publisher->publish(*message);
                        flag.alternate = false;
                        // Sleep for 1 seconds
                        std::this_thread::sleep_for(std::chrono::seconds(1));
                        // Spin once to handle callbacks
                        rclcpp::spin_some(node);
                        if (flag.status != -1) {
                            //Wait
                            while (flag.status == 2) {
                                std::this_thread::sleep_for(std::chrono::seconds(1));
                                printf("Waiting...\n");
                                // Spin once to handle callbacks
                                rclcpp::spin_some(node);
                            }
                            if (flag.status == 1) {
                                printf("Going to next step...\n");
                                std::this_thread::sleep_for(std::chrono::milliseconds(500));
                            }
                        }
                        else {
                            printf("Something went wrong.\n");
                        }
                    }
                    else {
                        message->data = "20";
                        RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
                        manual_publisher->publish(*message);
                        flag.alternate = true;
                        // Sleep for 1 seconds
                        std::this_thread::sleep_for(std::chrono::seconds(1));
                        // Spin once to handle callbacks
                        rclcpp::spin_some(node);
                        if (flag.status != -1) {
                            //Wait
                            while (flag.status == 2) {
                                std::this_thread::sleep_for(std::chrono::seconds(1));
                                printf("Waiting...\n");
                                // Spin once to handle callbacks
                                rclcpp::spin_some(node);
                            }
                            if (flag.status == 1) {
                                printf("Going to next step...\n");
                                std::this_thread::sleep_for(std::chrono::milliseconds(500));
                            }
                        }
                        else {
                            printf("Something went wrong.\n");
                        }
                    }
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                std::cout << "QV product detected." << std::endl;
                flag.QV = false;
            }
            else if (flag.choice == 2) {
                while (flag.toner == false) {
                    std::cout << "Toner product not detected." << std::endl;
                    if (flag.alternate == true) {
                        message->data = "2";
                        RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
                        manual_publisher->publish(*message);
                        flag.alternate = false;
                        // Sleep for 1 seconds
                        std::this_thread::sleep_for(std::chrono::seconds(1));
                        // Spin once to handle callbacks
                        rclcpp::spin_some(node);
                        if (flag.status != -1) {
                            //Wait
                            while (flag.status == 2) {
                                std::this_thread::sleep_for(std::chrono::seconds(1));
                                printf("Waiting...\n");
                                // Spin once to handle callbacks
                                rclcpp::spin_some(node);
                            }
                            if (flag.status == 1) {
                                printf("Going to next step...\n");
                                std::this_thread::sleep_for(std::chrono::milliseconds(500));
                            }
                        }
                        else {
                            printf("Something went wrong.\n");
                        }
                    }
                    else {
                        message->data = "20";
                        RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
                        manual_publisher->publish(*message);
                        flag.alternate = true;
                        // Sleep for 1 seconds
                        std::this_thread::sleep_for(std::chrono::seconds(1));
                        // Spin once to handle callbacks
                        rclcpp::spin_some(node);
                        if (flag.status != -1) {
                            //Wait
                            while (flag.status == 2) {
                                std::this_thread::sleep_for(std::chrono::seconds(1));
                                printf("Waiting...\n");
                                // Spin once to handle callbacks
                                rclcpp::spin_some(node);
                            }
                            if (flag.status == 1) {
                                printf("Going to next step...\n");
                                std::this_thread::sleep_for(std::chrono::milliseconds(500));
                            }
                        }
                        else {
                            printf("Something went wrong.\n");
                        }
                    }
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                std::cout << "Toner product detected." << std::endl;
                flag.toner = false;
            }
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            printf("Depth: %f\n", flag.depth);
        }
        else if (command == 3) {
            RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                }
            }
            else {
                printf("Something went wrong.\n");
            }

            message->data = "7";
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                }
            }
            else {
                printf("Something went wrong.\n");
            }

            message->data = "9";
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                }
            }
            else {
                printf("Something went wrong.\n");
            }
        }
        else if (command == 4) {
            RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                    std::this_thread::sleep_for(std::chrono::milliseconds(4000));
                }
            }
            else {
                printf("Something went wrong.\n");
            }

            message->data = "40";
            RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                    std::this_thread::sleep_for(std::chrono::milliseconds(3000));
                }
            }
            else {
                printf("Something went wrong.\n");
            }
        }
        else if (command == 5) {
            while (flag.outbound == false) {
                std::cout << "Outbound box not detected." << std::endl;
                if (flag.alternate == true) {
                    RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
                    message->data = "5";
                    manual_publisher->publish(*message);
                    flag.alternate = false;
                    // Sleep for 1 seconds
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                    if (flag.status != -1) {
                        //Wait
                        while (flag.status == 2) {
                            std::this_thread::sleep_for(std::chrono::seconds(1));
                            printf("Waiting...\n");
                            // Spin once to handle callbacks
                            rclcpp::spin_some(node);
                        }
                        if (flag.status == 1) {
                            printf("Going to next step...\n");
                        }
                    }
                    else {
                        printf("Something went wrong.\n");
                    }
                }
                else {
                    RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
                    message->data = "50";
                    manual_publisher->publish(*message);
                    flag.alternate = true;
                    // Sleep for 1 seconds
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                    if (flag.status != -1) {
                        //Wait
                        while (flag.status == 2) {
                            std::this_thread::sleep_for(std::chrono::seconds(1));
                            printf("Waiting...\n");
                            // Spin once to handle callbacks
                            rclcpp::spin_some(node);
                        }
                        if (flag.status == 1) {
                            printf("Going to next step...\n");
                        }
                    }
                    else {
                        printf("Something went wrong.\n");
                    }
                }
                // Spin once to handle callbacks
                rclcpp::spin_some(node);
            }
            std::cout << "Outbound box detected." << std::endl;
            flag.outbound = false;
        }
        else if (command == 6) {
            RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                }
            }
            else {
                printf("Something went wrong.\n");
            }

            message->data = "8";
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                }
            }
            else {
                printf("Something went wrong.\n");
            }

            message->data = "9";
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                }
            }
            else {
                printf("Something went wrong.\n");
            }
        }
        else if (command == 7) {
            RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                }
            }
            else {
                printf("Something went wrong.\n");
            }
        }
        else if (command == 8) {
            RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                }
            }
            else {
                printf("Something went wrong.\n");
            }
        }
        else if (command == 9) {
            RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                }
            }
            else {
                printf("Something went wrong.\n");
            }
        }
        else if (command == 10) {
            std::cout << "1.) Product 1: QV Cream" << std::endl;
            std::cout << "2.) Product 2: Toner" << std::endl;
            std::cin >> message->data;
            flag.choice = std::stoi(message->data);

            //Start Point
            message->data = "1";
            RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
            manual_publisher->publish(*message);
            flag.QV = false;
            flag.toner = false;
            flag.outbound = false;
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                    std::this_thread::sleep_for(std::chrono::seconds(8));
                }
            }
            else {
                printf("Something went wrong.\n");
            }

            //Scan for Product
            if (flag.choice == 1) {
                while (flag.QV == false) {
                    std::cout << "QV product not detected." << std::endl;
                    if (flag.alternate == true) {
                        message->data = "2";
                        RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
                        manual_publisher->publish(*message);
                        flag.alternate = false;
                        // Sleep for 1 seconds
                        std::this_thread::sleep_for(std::chrono::seconds(1));
                        // Spin once to handle callbacks
                        rclcpp::spin_some(node);
                        if (flag.status != -1) {
                            //Wait
                            while (flag.status == 2) {
                                std::this_thread::sleep_for(std::chrono::seconds(1));
                                printf("Waiting...\n");
                                // Spin once to handle callbacks
                                rclcpp::spin_some(node);
                            }
                            if (flag.status == 1) {
                                printf("Scanning for product...\n");
                                std::this_thread::sleep_for(std::chrono::milliseconds(500));
                                // Spin once to handle callbacks
                                rclcpp::spin_some(node);
                            }
                        }
                        else {
                            printf("Something went wrong.\n");
                        }
                    }
                    else {
                        message->data = "20";
                        RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
                        manual_publisher->publish(*message);
                        flag.alternate = true;

                        // Sleep for 1 seconds
                        std::this_thread::sleep_for(std::chrono::seconds(1));
                        // Spin once to handle callbacks
                        rclcpp::spin_some(node);
                        if (flag.status != -1) {
                            //Wait
                            while (flag.status == 2) {
                                std::this_thread::sleep_for(std::chrono::seconds(1));
                                printf("Waiting...\n");
                                // Spin once to handle callbacks
                                rclcpp::spin_some(node);
                            }
                            if (flag.status == 1) {
                                printf("Scanning for product...\n");
                                std::this_thread::sleep_for(std::chrono::milliseconds(500));
                                // Spin once to handle callbacks
                                rclcpp::spin_some(node);
                            }
                        }
                        else {
                            printf("Something went wrong.\n");
                        }
                    }
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                std::cout << "QV product detected." << std::endl;
                flag.QV = false;
            }
            else if (flag.choice == 2) {
                while (flag.toner == false) {
                    std::cout << "Toner product not detected." << std::endl;
                    if (flag.alternate == true) {
                        message->data = "2";
                        RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
                        manual_publisher->publish(*message);
                        flag.alternate = false;

                        // Sleep for 1 seconds
                        std::this_thread::sleep_for(std::chrono::seconds(1));
                        // Spin once to handle callbacks
                        rclcpp::spin_some(node);
                        if (flag.status != -1) {
                            //Wait
                            while (flag.status == 2) {
                                std::this_thread::sleep_for(std::chrono::seconds(1));
                                printf("Waiting...\n");
                                // Spin once to handle callbacks
                                rclcpp::spin_some(node);
                            }
                            if (flag.status == 1) {
                                printf("Scanning for product...\n");
                                std::this_thread::sleep_for(std::chrono::milliseconds(500));
                                // Spin once to handle callbacks
                                rclcpp::spin_some(node);
                            }
                        }
                        else {
                            printf("Something went wrong.\n");
                        }
                    }
                    else {
                        message->data = "20";
                        RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
                        manual_publisher->publish(*message);
                        flag.alternate = true;

                        // Sleep for 1 seconds
                        std::this_thread::sleep_for(std::chrono::seconds(1));
                        // Spin once to handle callbacks
                        rclcpp::spin_some(node);
                        if (flag.status != -1) {
                            //Wait
                            while (flag.status == 2) {
                                std::this_thread::sleep_for(std::chrono::seconds(1));
                                printf("Waiting...\n");
                                // Spin once to handle callbacks
                                rclcpp::spin_some(node);
                            }
                            if (flag.status == 1) {
                                printf("Scanning for product...\n");
                                std::this_thread::sleep_for(std::chrono::milliseconds(500));
                                // Spin once to handle callbacks
                                rclcpp::spin_some(node);
                            }
                        }
                        else {
                            printf("Something went wrong.\n");
                        }
                    }
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                std::cout << "Toner product detected." << std::endl;
                flag.toner = false;
            }

            //Attach Product
            message->data = "3";
            RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
            }
            else {
                printf("Something went wrong.\n");
            }

            message->data = "7";
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
            }
            else {
                printf("Something went wrong.\n");
            }

            message->data = "9";
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
            }
            else {
                printf("Something went wrong.\n");
            }

            //Outbound Lane
            message->data = "4";
            RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                    std::this_thread::sleep_for(std::chrono::milliseconds(4000));
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
            }
            else {
                printf("Something went wrong.\n");
            }

            message->data = "40";
            RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                    std::this_thread::sleep_for(std::chrono::milliseconds(3000));
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
            }
            else {
                printf("Something went wrong.\n");
            }

            message->data = "6";
            RCLCPP_INFO(node->get_logger(), "Publishing: '%s'", message->data.c_str());
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
            }
            else {
                printf("Something went wrong.\n");
            }

            message->data = "8";
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
            }
            else {
                printf("Something went wrong.\n");
            }

            message->data = "9";
            manual_publisher->publish(*message);
            // Sleep for 1 seconds
            std::this_thread::sleep_for(std::chrono::seconds(1));
            // Spin once to handle callbacks
            rclcpp::spin_some(node);
            if (flag.status != -1) {
                //Wait
                while (flag.status == 2) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                    printf("Waiting...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
                if (flag.status == 1) {
                    printf("Going to next step...\n");
                    // Spin once to handle callbacks
                    rclcpp::spin_some(node);
                }
            }
            else {
                printf("Something went wrong.\n");
            }
        }
    }

    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
