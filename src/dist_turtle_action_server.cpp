#include <memory>
#include <thread>
#include <cmath>

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"

#include "geometry_msgs/msg/twist.hpp"
#include "turtlesim/msg/pose.hpp"

#include "my_sercond_package/action/dist_turtle.hpp"

using namespace std::placeholders;

class DistTurtleActionServer : public rclcpp::Node
{
public:
    using DistTurtle = my_sercond_package::action::DistTurtle;
    using GoalHandle = rclcpp_action::ServerGoalHandle<DistTurtle>;

    DistTurtleActionServer()
    : Node("dist_turtle_action_server")
    {
        action_server_ = rclcpp_action::create_server<DistTurtle>(
            this,
            "dist_turtle",
            std::bind(&DistTurtleActionServer::handle_goal, this, _1, _2),
            std::bind(&DistTurtleActionServer::handle_cancel, this, _1),
            std::bind(&DistTurtleActionServer::handle_accepted, this, _1));

        pub_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel",10);

        sub_ = this->create_subscription<turtlesim::msg::Pose>(
            "/turtle1/pose",
            10,
            std::bind(&DistTurtleActionServer::pose_callback,this,_1));
    }

private:
    rclcpp_action::Server<DistTurtle>::SharedPtr action_server_;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr pub_;
    rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr sub_;

    turtlesim::msg::Pose current_pose;

    void pose_callback(const turtlesim::msg::Pose::SharedPtr msg)
    {
        current_pose = *msg;
    }

    rclcpp_action::GoalResponse handle_goal(
        const rclcpp_action::GoalUUID &,
        std::shared_ptr<const DistTurtle::Goal>)
    {
        return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
    }

    rclcpp_action::CancelResponse handle_cancel(
        const std::shared_ptr<GoalHandle>)
    {
        return rclcpp_action::CancelResponse::ACCEPT;
    }

    void handle_accepted(const std::shared_ptr<GoalHandle> goal_handle)
    {
        std::thread{std::bind(&DistTurtleActionServer::execute,this,_1),goal_handle}.detach();
    }

    void execute(const std::shared_ptr<GoalHandle> goal_handle)
    {
        auto result = std::make_shared<DistTurtle::Result>();
        auto feedback = std::make_shared<DistTurtle::Feedback>();

        double target = goal_handle->get_goal()->dist;
        double moved = 0;

        geometry_msgs::msg::Twist msg;
        msg.linear.x = goal_handle->get_goal()->linear_x;
        msg.angular.z = goal_handle->get_goal()->angular_z;

        rclcpp::Rate rate(10);

        while(rclcpp::ok() && moved < target)
        {
            pub_->publish(msg);

            moved += 0.1;

            feedback->remained_dist = target - moved;
            goal_handle->publish_feedback(feedback);

            rate.sleep();
        }

        msg.linear.x = 0;
        msg.angular.z = 0;
        pub_->publish(msg);

        result->pos_x = current_pose.x;
        result->pos_y = current_pose.y;
        result->pos_theta = current_pose.theta;
        result->result_dist = moved;

        goal_handle->succeed(result);
    }
};

int main(int argc,char **argv)
{
    rclcpp::init(argc,argv);
    rclcpp::spin(std::make_shared<DistTurtleActionServer>());
    rclcpp::shutdown();
}