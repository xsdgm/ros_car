#include <chrono>
#include <functional>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"

class KeyboardControl : public rclcpp::Node
{
public:
  KeyboardControl()
  : Node("keyboard_control")
  {
    publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);
    
    // 提示信息
    RCLCPP_INFO(this->get_logger(), "Keyboard Control Node Started");
    RCLCPP_INFO(this->get_logger(), "Use the following keys to control the robot:");
    RCLCPP_INFO(this->get_logger(), "W - Move forward");
    RCLCPP_INFO(this->get_logger(), "S - Move backward");
    RCLCPP_INFO(this->get_logger(), "A - Turn left");
    RCLCPP_INFO(this->get_logger(), "D - Turn right");
    RCLCPP_INFO(this->get_logger(), "X - Stop");
    RCLCPP_INFO(this->get_logger(), "Press Ctrl+C to exit");
  }

  void publish_velocity(float linear_x, float angular_z)
  {
    auto message = geometry_msgs::msg::Twist();
    message.linear.x = linear_x;
    message.angular.z = angular_z;
    
    publisher_->publish(message);
  }

private:
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  
  auto node = std::make_shared<KeyboardControl>();
  
  // 简单的键盘控制逻辑
  char key;
  float linear_velocity = 0.0;
  float angular_velocity = 0.0;
  const float LINEAR_SPEED = 0.5;
  const float ANGULAR_SPEED = 0.5;
  
  RCLCPP_INFO(node->get_logger(), "Enter command (w/a/s/d/x): ");
  
  while (rclcpp::ok()) {
    std::cin >> key;
    
    switch (key) {
      case 'w':
      case 'W':
        linear_velocity = LINEAR_SPEED;
        angular_velocity = 0.0;
        RCLCPP_INFO(node->get_logger(), "Moving forward");
        break;
        
      case 's':
      case 'S':
        linear_velocity = -LINEAR_SPEED;
        angular_velocity = 0.0;
        RCLCPP_INFO(node->get_logger(), "Moving backward");
        break;
        
      case 'a':
      case 'A':
        linear_velocity = 0.0;
        angular_velocity = ANGULAR_SPEED;
        RCLCPP_INFO(node->get_logger(), "Turning left");
        break;
        
      case 'd':
      case 'D':
        linear_velocity = 0.0;
        angular_velocity = -ANGULAR_SPEED;
        RCLCPP_INFO(node->get_logger(), "Turning right");
        break;
        
      case 'x':
      case 'X':
        linear_velocity = 0.0;
        angular_velocity = 0.0;
        RCLCPP_INFO(node->get_logger(), "Stopping");
        break;
        
      default:
        RCLCPP_WARN(node->get_logger(), "Invalid key. Use w/a/s/d/x");
        continue;
    }
    
    node->publish_velocity(linear_velocity, angular_velocity);
    RCLCPP_INFO(node->get_logger(), "Enter command (w/a/s/d/x): ");
  }
  
  rclcpp::shutdown();
  return 0;
}