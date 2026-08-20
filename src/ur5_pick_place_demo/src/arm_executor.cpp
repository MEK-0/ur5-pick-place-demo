#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"

#include "trajectory_msgs/msg/joint_trajectory.hpp"
#include "control_msgs/action/follow_joint_trajectory.hpp"

class ArmExecutor : public rclcpp::Node
{
public:
  using FollowJointTrajectory =
    control_msgs::action::FollowJointTrajectory;

  using GoalHandleFollowJointTrajectory =
    rclcpp_action::ClientGoalHandle<FollowJointTrajectory>;

  ArmExecutor()
  : Node("arm_executor")
  {
    trajectory_subscription_ =
      this->create_subscription<trajectory_msgs::msg::JointTrajectory>(
        "/pick_place/target_trajectory",
        10,
        std::bind(
          &ArmExecutor::trajectory_callback,
          this,
          std::placeholders::_1
        )
      );

    action_client_ =
      rclcpp_action::create_client<FollowJointTrajectory>(
        this,
        "/scaled_joint_trajectory_controller/follow_joint_trajectory"
      );

    RCLCPP_INFO(
      this->get_logger(),
      "Arm executor started."
    );
  }

private:
  void trajectory_callback(
    const trajectory_msgs::msg::JointTrajectory & trajectory
  )
  {
    RCLCPP_INFO(
      this->get_logger(),
      "Received target trajectory."
    );

    if (!action_client_->wait_for_action_server(
          std::chrono::seconds(2)))
    {
      RCLCPP_ERROR(
        this->get_logger(),
        "FollowJointTrajectory action server not available."
      );

      return;
    }

    FollowJointTrajectory::Goal goal;

    goal.trajectory = trajectory;

    auto send_goal_options =
      rclcpp_action::Client<FollowJointTrajectory>::SendGoalOptions();

    send_goal_options.goal_response_callback =
      std::bind(
        &ArmExecutor::goal_response_callback,
        this,
        std::placeholders::_1
      );

    send_goal_options.feedback_callback =
      std::bind(
        &ArmExecutor::feedback_callback,
        this,
        std::placeholders::_1,
        std::placeholders::_2
      );

    send_goal_options.result_callback =
      std::bind(
        &ArmExecutor::result_callback,
        this,
        std::placeholders::_1
      );

    RCLCPP_INFO(
      this->get_logger(),
      "Sending trajectory goal to UR5 controller..."
    );

    action_client_->async_send_goal(
      goal,
      send_goal_options
    );
  }

  void goal_response_callback(
    const GoalHandleFollowJointTrajectory::SharedPtr & goal_handle
  )
  {
    if (!goal_handle)
    {
      RCLCPP_ERROR(
        this->get_logger(),
        "Trajectory goal was rejected."
      );
    }
    else
    {
      RCLCPP_INFO(
        this->get_logger(),
        "Trajectory goal accepted."
      );
    }
  }

  void feedback_callback(
    GoalHandleFollowJointTrajectory::SharedPtr,
    const std::shared_ptr<
      const FollowJointTrajectory::Feedback
    > feedback)
  {
    if (!feedback->actual.positions.empty())
    {
      RCLCPP_INFO(
        this->get_logger(),
        "Controller feedback received."
      );
    }
  }

  void result_callback(
    const GoalHandleFollowJointTrajectory::WrappedResult & result
  )
  {
    switch (result.code)
    {
      case rclcpp_action::ResultCode::SUCCEEDED:
        RCLCPP_INFO(
          this->get_logger(),
          "Trajectory completed successfully."
        );
        break;

      case rclcpp_action::ResultCode::ABORTED:
        RCLCPP_ERROR(
          this->get_logger(),
          "Trajectory was aborted."
        );
        break;

      case rclcpp_action::ResultCode::CANCELED:
        RCLCPP_WARN(
          this->get_logger(),
          "Trajectory was canceled."
        );
        break;

      default:
        RCLCPP_ERROR(
          this->get_logger(),
          "Unknown trajectory result."
        );
        break;
    }
  }

  rclcpp::Subscription<
    trajectory_msgs::msg::JointTrajectory
  >::SharedPtr trajectory_subscription_;

  rclcpp_action::Client<
    FollowJointTrajectory
  >::SharedPtr action_client_;
};

int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);

  auto node =
    std::make_shared<ArmExecutor>();

  rclcpp::spin(node);

  rclcpp::shutdown();

  return 0;
}