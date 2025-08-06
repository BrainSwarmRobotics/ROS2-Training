#ifndef MOBILE_ROBOT_HARDWARE__MOBILE_ROBOT_HARDWARE_HPP
#define MOBILE_ROBOT_HARDWARE__MOBILE_ROBOT_HARDWARE_HPP

#include "hardware_interface/system_interface.hpp"
#include "std_msgs/msg/float64_multi_array.hpp"
#include "std_msgs/msg/float32_multi_array.hpp"
#include <rclcpp/rclcpp.hpp>
#include <vector>
#include <sensor_msgs/msg/joint_state.hpp>


namespace mobile_robot_hardware
{
class MobileRobotHardware : public hardware_interface::SystemInterface
{
public:
    hardware_interface::CallbackReturn on_init(const hardware_interface::HardwareInfo &info) override;
    std::vector<hardware_interface::StateInterface> export_state_interfaces() override;
    std::vector<hardware_interface::CommandInterface> export_command_interfaces() override;
    hardware_interface::return_type read(const rclcpp::Time &time, const rclcpp::Duration &period) override;
    hardware_interface::return_type write(const rclcpp::Time &time, const rclcpp::Duration &period) override;

private:
    size_t num_joints_;  // Number of joints
    std::vector<double> position_commands_; // Target angles (commands)
    std::vector<double> position_states_;   // Encoder angles (states)
    std::vector<double> velocity_states_;   // Velocity Calculated from RPM of Encoder Values

    // ROS 2 Publisher and Subscriber
    rclcpp::Publisher<std_msgs::msg::Float64MultiArray>::SharedPtr target_angle_publisher_; // Publishes target_angle
    // Declare the subscriber for joint_states
    rclcpp::Subscription<std_msgs::msg::Float32MultiArray>::SharedPtr joint_states_subscriber_;


    rclcpp::Executor::SharedPtr executor_;
    std::thread executor_thread_;

    // ROS 2 Node
    rclcpp::Node::SharedPtr node_;

    // Send command to motor
    void send_command_to_motor(size_t joint_index, double position);
    void joint_states_callback(const std_msgs::msg::Float32MultiArray::SharedPtr msg);
};
} // namespace mobile_robot_hardware

#endif // MOBILE_ROBOT_HARDWARE__MOBILE_ROBOT_HARDWARE_HPP

