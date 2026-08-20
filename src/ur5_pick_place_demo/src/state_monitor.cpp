#include <memory>
 #include <string>
 
 #include "rclcpp/rclcpp.hpp"
 #include "sensor_msgs/msg/joint_state.hpp"
 
 class StateMonitor : public rclcpp::Node
 {
 public:
 StateMonitor()
 : Node("state_monitor")
 {
 subscription_ = this->create_subscription<sensor_msgs::msg::JointState>(
 "/joint_states",
 10,
 std::bind(
 &StateMonitor::joint_state_callback,
 this,
 std::placeholders::_1
 )
 );
 
 RCLCPP_INFO(
 this->get_logger(),
 "State monitor started. Listening to /joint_states"
 );
 }
 
 private:
 void joint_state_callback(
 const sensor_msgs::msg::JointState & msg
 ) const
 {
 RCLCPP_INFO(
 this->get_logger(),
 "Received joint state message with %zu joints",
 msg.name.size()
 );
 
 for (std::size_t i = 0; i < msg.name.size(); ++i)
 {
 if (i < msg.position.size())
 {
 RCLCPP_INFO(
 this->get_logger(),
 "%s = %.3f rad",
 msg.name[i].c_str(),
 msg.position[i]
 );
 }
 }
 
 RCLCPP_INFO(this->get_logger(), "--------------------");
 }
 
 rclcpp::Subscription<
 sensor_msgs::msg::JointState
 >::SharedPtr subscription_;
 };
 
 int main(int argc, char ** argv)
 {
 rclcpp::init(argc, argv);
 
 auto node = std::make_shared<StateMonitor>();
 
 rclcpp::spin(node);
 
 rclcpp::shutdown();
 
 return 0;
 }