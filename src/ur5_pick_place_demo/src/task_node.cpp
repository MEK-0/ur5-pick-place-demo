#include <chrono>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "trajectory_msgs/msg/joint_trajectory.hpp"
#include "trajectory_msgs/msg/joint_trajectory_point.hpp"

using namespace std::chrono_literals;

class TaskNode : public rclcpp::Node
{
    public:
    TaskNode()
    : Node("task_node")
    {
        publisher_ =
        this->create_publisher<trajectory_msgs::msg::JointTrajectory>(
            "/pick_place/target_trajectory",
            10
        );

        timer_ = this->create_wall_timer(
            2s,
            std::bind(&TaskNode::publish_target, this)
        );

        RCLCPP_INFO(
            this->get_logger(),
            "Task Node started."
        );
    }

    private:
     void publish_target()
     {
        trajectory_msgs::msg::JointTrajectory trajectory;

        trajectory.joint_names = {
            "shoulder_pan_joint",
            "shoulder_lift_joint",
            "elbow_joint",
            "wrist_1_joint",
            "wrist_2_joint",
            "wrist_3_joint"
        };

        trajectory_msgs::msg::JointTrajectoryPoint point;

        point.positions = {
            0.30,
            -1.20,
            1.00,
            -1.20,
            0.40,
            0.00
        };

        point.time_from_start.sec = 3;
        point.time_from_start.nanosec = 0;

        trajectory.points.push_back(point);

        publisher_ -> publish(trajectory);

        RCLCPP_INFO(
            this ->get_logger(),
            "Published PICK target trajectory."
        );
     }

     rclcpp::Publisher<
      trajectory_msgs::msg::JointTrajectory
      >::SharedPtr publisher_;

      rclcpp::TimerBase::SharedPtr timer_;
};


int main (int argc, char ** argv)
{
    rclcpp::init(argc, argv);

    auto node = std::make_shared<TaskNode>();

    rclcpp::spin(node);

    rclcpp::shutdown();

    return 0;
}