#include "rclcpp/rclcpp.hpp"
#include "tm_msgs/srv/set_positions.hpp"
#include "tm_msgs/srv/set_io.hpp"
#include "tm_msgs/srv/send_script.hpp"
#include "std_msgs/msg/string.hpp" 
#include "std_msgs/msg/int32.hpp"
#include "std_msgs/msg/float32.hpp"
#include "geometry_msgs/msg/pose_stamped.hpp"

#include <iostream>
#include <chrono>
#include <cstdlib>
#include <memory>
#include <queue>
#include <functional>

std::queue<std::function<void()>> service_calls;
std::mutex queue_mutex;
std::condition_variable queue_cv;

using namespace std::chrono_literals;

void service_call_thread_func() {
    while (true) {
        std::function<void()> service_call;

        {
            std::unique_lock<std::mutex> lock(queue_mutex);
            queue_cv.wait(lock, []{ return !service_calls.empty(); });
            service_call = std::move(service_calls.front());
            service_calls.pop();
        }

        service_call();
    }
}

void add_service_call(std::function<void()> service_call) {
    std::thread([service_call]() {
        service_call();
    }).detach();
}

/*
* Point1:
* This function is used to move the end effector of the TM5-700 to a pre-set coordinate point 1.
*/
bool StartPoint(rclcpp::Client<tm_msgs::srv::SetPositions>::SharedPtr client) {
    std::cout << "StartPoint function called" << std::endl;
    rclcpp::executors::SingleThreadedExecutor executor;

    //Set a request to move the TM5-700 by pushing in 6 joint values.
    auto request = std::make_shared<tm_msgs::srv::SetPositions::Request>();
    request->motion_type = tm_msgs::srv::SetPositions::Request::PTP_J;
    //These values have been set to move the TM5-700 back to the center.
    request->positions.push_back(1.3302);
    request->positions.push_back(0.7671);
    request->positions.push_back(-1.6754);
    request->positions.push_back(-0.6611);
    request->positions.push_back(-1.5748);
    request->positions.push_back(-0.2394);
    //Set the speed of the TM5-700
    request->velocity = 70;//Percentage
    request->acc_time = 2;//ms
    request->blend_percentage = 10;
    request->fine_goal  = false;

    //Wait for the service to be available by checking every 1 seconds
    while (!client->wait_for_service(1s)) {
        if (!rclcpp::ok()) {
            std::cout << "Interrupted while waiting for the service. Exiting." << std::endl;
            return false;
        }
        std::cout << "Service not available, waiting again..." << std::endl;
    }

    // Create a promise and get its future
    std::promise<bool> promise;
    std::future<bool> future = promise.get_future();

    // Send the request to the service.
    auto result = client->async_send_request(request,
        [&promise](rclcpp::Client<tm_msgs::srv::SetPositions>::SharedFuture future) {
            if (future.get()->ok) {
                promise.set_value(true);
            } else {
                promise.set_value(false);
            }
        }
    );

    // Block until the future is set
    future.wait();
    return true;
}

/*
* DepthPoint1:
* This function is used to move the end effector of the TM5-700 to a pre-set coordinate point 1.
*/
bool setPoint(rclcpp::Client<tm_msgs::srv::SetPositions>::SharedPtr client, float *x, float *y, float *z, double *rx, double *ry, double *rz) {
    rclcpp::executors::SingleThreadedExecutor executor;
    //Set a request to move the TM5-700 by pushing in 6 cartesian values.
    auto request = std::make_shared<tm_msgs::srv::SetPositions::Request>();
    request->motion_type = tm_msgs::srv::SetPositions::Request::PTP_T;
    //These values have been set to move the TM5-700 back to the center.
    // float x = 0.100;
    // float y = -0.600;
    // float z = 0.76;
    request->positions.push_back(*x);
    request->positions.push_back(*y);
    request->positions.push_back(*z);
    request->positions.push_back(*rx);
    request->positions.push_back(*ry);
    request->positions.push_back(*rz);
    //Set the speed of the TM5-700
    request->velocity = 70;//Percentage
    request->acc_time = 2;//ms
    request->blend_percentage = 10;
    request->fine_goal  = false;

    //Send the request to the service.
    // auto result = client->async_send_request(request);

    // Create a promise and get its future
    std::promise<bool> promise;
    std::future<bool> future = promise.get_future();

    // Send the request to the service.
    auto result = client->async_send_request(request,
        [&promise](rclcpp::Client<tm_msgs::srv::SetPositions>::SharedFuture future) {
            if (future.get()->ok) {
                promise.set_value(true);
            } else {
                promise.set_value(false);
            }
        }
    );

    // Block until the future is set
    future.wait();

    return true;
}

bool highSuction(rclcpp::Client<tm_msgs::srv::SetIO>::SharedPtr client) {
    rclcpp::executors::SingleThreadedExecutor executor;

    //Set a request to change the state of digital pin 0
    auto request = std::make_shared<tm_msgs::srv::SetIO::Request>();
    request->module = tm_msgs::srv::SetIO::Request::MODULE_CONTROLBOX;
    request->type = tm_msgs::srv::SetIO::Request::TYPE_DIGITAL_OUT;
    request->pin = 0;
    request->state = tm_msgs::srv::SetIO::Request::STATE_ON;

    //Send the request to the service.
    // auto result = client->async_send_request(request);

    // Create a promise and get its future
    std::promise<bool> promise;
    std::future<bool> future = promise.get_future();

    // Send the request to the service.
    auto result = client->async_send_request(request,
        [&promise](rclcpp::Client<tm_msgs::srv::SetIO>::SharedFuture future) {
            if (future.get()->ok) {
                promise.set_value(true);
            } else {
                promise.set_value(false);
            }
        }
    );

    // Block until the future is set
    future.wait();

    return true;
}

bool lowSuction(rclcpp::Client<tm_msgs::srv::SetIO>::SharedPtr client) {
    rclcpp::executors::SingleThreadedExecutor executor;

    //Set a request to change the state of digital pin 0
    auto request = std::make_shared<tm_msgs::srv::SetIO::Request>();
    request->module = tm_msgs::srv::SetIO::Request::MODULE_CONTROLBOX;
    request->type = tm_msgs::srv::SetIO::Request::TYPE_DIGITAL_OUT;
    request->pin = 0;
    request->state = tm_msgs::srv::SetIO::Request::STATE_OFF;

    //Send the request to the service.
    // auto result = client->async_send_request(request);

    // Create a promise and get its future
    std::promise<bool> promise;
    std::future<bool> future = promise.get_future();

    // Send the request to the service.
    auto result = client->async_send_request(request,
        [&promise](rclcpp::Client<tm_msgs::srv::SetIO>::SharedFuture future) {
            if (future.get()->ok) {
                promise.set_value(true);
            } else {
                promise.set_value(false);
            }
        }
    );

    // Block until the future is set
    future.wait();

    return true;
}

bool send_cmd(rclcpp::Client<tm_msgs::srv::SendScript>::SharedPtr client){
    rclcpp::executors::SingleThreadedExecutor executor;

    std::string cmd = "ScriptExit()";
    auto request = std::make_shared<tm_msgs::srv::SendScript::Request>();
    request->id = "demo";
    request->script = cmd;

    while (!client->wait_for_service(1s)) {
    if (!rclcpp::ok()) {
        RCLCPP_ERROR_STREAM(rclcpp::get_logger("rclcpp"), "Interrupted while waiting for the service. Exiting.");
        return false;
    }
    RCLCPP_INFO_STREAM(rclcpp::get_logger("rclcpp"), "service not available, waiting again...");
    }

    //Send the request to the service.
    // auto result = client->async_send_request(request);

    // Create a promise and get its future
    std::promise<bool> promise;
    std::future<bool> future = promise.get_future();

    // Send the request to the service.
    auto result = client->async_send_request(request,
        [&promise](rclcpp::Client<tm_msgs::srv::SendScript>::SharedFuture future) {
            if (future.get()->ok) {
                promise.set_value(true);
            } else {
                promise.set_value(false);
            }
        }
    );

    // Block until the future is set
    future.wait();

    return true;
}

int main(int argc, char **argv) {
    // Initialize the ROS 2 system
    rclcpp::init(argc, argv);
    // Initialize the node
    std::shared_ptr<rclcpp::Node> node = rclcpp::Node::make_shared("move");

    // Create clients to the services
    rclcpp::Client<tm_msgs::srv::SetPositions>::SharedPtr moveClient = node->create_client<tm_msgs::srv::SetPositions>("set_positions");
    rclcpp::Client<tm_msgs::srv::SetIO>::SharedPtr IOClient = node->create_client<tm_msgs::srv::SetIO>("set_io");
    rclcpp::Client<tm_msgs::srv::SendScript>::SharedPtr listenClient = node->create_client<tm_msgs::srv::SendScript>("send_script");

    auto feedback_publisher = node->create_publisher<std_msgs::msg::String>("feedback", 10);
    auto ready_message = std::make_shared<std_msgs::msg::String>();
    auto wait_message = std::make_shared<std_msgs::msg::String>();
    auto fail_message = std::make_shared<std_msgs::msg::String>();
    ready_message->data = "Ready";
    wait_message->data = "Wait";
    fail_message->data = "Fail";

    // Initialize variables
    std::thread service_call_thread(service_call_thread_func);
    std::string last_command = "";
    float xAxis = 0.0;
    float yAxis = 0.0;
    float zAxis = 0.0;
    double rxAxis = 0.0;
    double ryAxis = 0.0;
    double rzAxis = 0.0;
    float *x = &xAxis;
    float *y = &yAxis;
    float *z = &zAxis;
    double *rx = &rxAxis;
    double *ry = &ryAxis;
    double *rz = &rzAxis;

    float depth_val = 0;
    float multiplier = 0.7305;
    float distance_to_ground = 0;
    float *depth = &depth_val;

    bool reverse_movement = false;

    std::vector<std::thread> threads;  // Add this line

    // Create a subscriber to the "command" topic
    auto command_callback = [node, moveClient, IOClient, listenClient, &last_command, x, y, z, rx, ry, rz, depth, multiplier, &distance_to_ground, &reverse_movement, feedback_publisher, ready_message, fail_message, wait_message](const std_msgs::msg::String::SharedPtr msg) {
    if (msg->data != last_command) {
        last_command = msg->data;
            add_service_call([msg, node, moveClient, IOClient, listenClient, x, y, z, rx, ry, rz, depth, multiplier, &distance_to_ground, &reverse_movement, feedback_publisher, ready_message, fail_message, wait_message] {
                if (msg->data == "1") {
                    feedback_publisher->publish(*wait_message);
                    std::cout << "Moving to Point 1." << std::endl;
                    StartPoint(moveClient);
                    feedback_publisher->publish(*ready_message);
                }
                else if (msg->data == "2" || msg->data == "20") {
                    feedback_publisher->publish(*wait_message);
                    std::cout << "Moving along Y-Axis." << std::endl;
                    if (reverse_movement == false) {
                        if (*y >= -0.5) {
                        *y -= 0.032;
                        }
                        else {
                            *y += 0.032;
                            reverse_movement = true;
                        }
                    }
                    else if (reverse_movement == true) {
                        if (*y <= -0.220) {
                            *y += 0.032;
                        }
                        else {
                            *y -= 0.032;
                            reverse_movement = false;
                        }
                    }
                    setPoint(moveClient, x, y, z, rx, ry, rz);
                    feedback_publisher->publish(*ready_message);
                }
                else if ((msg->data == "3")) {
                    feedback_publisher->publish(*wait_message);
                    std::cout << "Lowering to Point 1." << std::endl;
                    //Calculate the distance to lower from depth
                    float depth_val = (*depth / 1000.0);
                    distance_to_ground = (depth_val * multiplier) - 0.008;
                    *z = *z - distance_to_ground;
                    //Move the end effector in the positive Y Axis to offset in the depth camera
                    *y -= 0.1;
                    setPoint(moveClient, x, y, z, rx, ry, rz);
                    feedback_publisher->publish(*ready_message);
                }
                else if (msg->data == "4") {
                    feedback_publisher->publish(*wait_message);
                    std::cout << "Moving above Tote Box" << std::endl;
                    //Move the end effector in the positive X Axis to go towards the outbound box.
                    *z += distance_to_ground;
                    setPoint(moveClient, x, y, z, rx, ry, rz);
                    feedback_publisher->publish(*ready_message);
                }
                else if (msg->data == "40") {
                    feedback_publisher->publish(*wait_message);
                    std::cout << "Moving to Outbound Lane." << std::endl;
                    //Move the end effector in the positive X Axis to go towards the outbound box.
                    *x -= 0.2;
                    setPoint(moveClient, x, y, z, rx, ry, rz);
                    feedback_publisher->publish(*ready_message);
                }
                else if (msg->data == "5" || msg->data == "50") {
                    feedback_publisher->publish(*wait_message);
                    std::cout << "Moving along Y-Axis." << std::endl;
                    if (reverse_movement == false) {
                        if (*y >= -0.5) {
                        *y -= 0.032;
                        }
                        else {
                            *y += 0.032;
                            reverse_movement = true;
                        }
                    }
                    else if (reverse_movement == true) {
                        if (*y <= -0.220) {
                            *y += 0.032;
                        }
                        else {
                            *y -= 0.032;
                            reverse_movement = false;
                        }
                    }
                    setPoint(moveClient, x, y, z, rx, ry, rz);
                    feedback_publisher->publish(*ready_message);
                }
                else if (msg->data == "6") {
                    feedback_publisher->publish(*wait_message);
                    *z = *z - distance_to_ground + 0.05;
                    //Move the end effector in the positive Y Axis to offset in the depth camera
                    *y -= 0.1;
                    setPoint(moveClient, x, y, z, rx, ry, rz);
                    feedback_publisher->publish(*ready_message);
                }
                else if (msg->data == "7") {
                    feedback_publisher->publish(*wait_message);
                    highSuction(IOClient);
                    feedback_publisher->publish(*ready_message);
                }
                else if (msg->data == "8") {
                    feedback_publisher->publish(*wait_message);
                    lowSuction(IOClient);
                    feedback_publisher->publish(*ready_message);
                }
                else if (msg->data == "9") {
                    feedback_publisher->publish(*wait_message);
                    send_cmd(listenClient);
                    feedback_publisher->publish(*ready_message);
                }
                else {
                    RCLCPP_ERROR(node->get_logger(), "Invalid command.");
                }
            });
        }
    };
    auto subscriber = node->create_subscription<std_msgs::msg::String>("command", 10, command_callback);

    //Subscribe to the tool_pose topic
    auto tool_pose_callback = [&xAxis, &yAxis, &zAxis, &rxAxis, &ryAxis, &rzAxis](const geometry_msgs::msg::PoseStamped::SharedPtr msg) {
        xAxis = msg->pose.position.x;
        yAxis = msg->pose.position.y;
        zAxis = msg->pose.position.z;

        // Convert quaternion to Euler angles
        double siny_cosp = +2.0 * (msg->pose.orientation.w * msg->pose.orientation.z + msg->pose.orientation.x * msg->pose.orientation.y);
        double cosy_cosp = +1.0 - 2.0 * (msg->pose.orientation.y * msg->pose.orientation.y + msg->pose.orientation.z * msg->pose.orientation.z);  
        rzAxis = atan2(siny_cosp, cosy_cosp);

        double sinp = +2.0 * (msg->pose.orientation.w * msg->pose.orientation.y - msg->pose.orientation.z * msg->pose.orientation.x);
        if (fabs(sinp) >= 1)
            ryAxis = copysign(M_PI / 2, sinp); // use 90 degrees if out of range
        else
            ryAxis = asin(sinp);

        double sinr_cosp = +2.0 * (msg->pose.orientation.w * msg->pose.orientation.x + msg->pose.orientation.y * msg->pose.orientation.z);
        double cosr_cosp = +1.0 - 2.0 * (msg->pose.orientation.x * msg->pose.orientation.x + msg->pose.orientation.y * msg->pose.orientation.y);
        rxAxis = atan2(sinr_cosp, cosr_cosp);
    };
    auto tool_callback = node->create_subscription<geometry_msgs::msg::PoseStamped>("tool_pose", 10, tool_pose_callback);


    // Define the depth callback function
    auto depth_callback = [&depth](const std_msgs::msg::Float32::SharedPtr msg) -> void {
        *depth = msg->data;
    };
    // Create the subscription
    auto depth_subscriber = node->create_subscription<std_msgs::msg::Float32>("average_depth", 10, depth_callback);


    // Spin the node in a separate thread
    std::thread spin_thread([&]() {
        rclcpp::spin(node);
    });

    // Wait for the spin thread to finish
    spin_thread.join();

    service_call_thread.join(); // Join the service_call_thread after execution

    rclcpp::shutdown();
    return 0;
}
