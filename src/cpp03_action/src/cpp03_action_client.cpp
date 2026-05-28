#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "base_interfaces_demo/action/progress.hpp"

using base_interfaces_demo::action::Progress;

class ProgressActionClient : public rclcpp::Node
{
public:
  ProgressActionClient():Node("progress_action_client"){
    RCLCPP_INFO(this->get_logger(),"动作客户端节点已创建！");
  }
};

int main(int argc,char* argv[]){
  //初始化ROS2
  rclcpp::init(argc,argv);
  //创建一个节点
  auto action_client_node = std::make_shared<ProgressActionClient>();
  //spin ActionClient节点
  rclcpp::spin(action_client_node);
  //释放资源
  rclcpp::shutdown();
  return 0;
}