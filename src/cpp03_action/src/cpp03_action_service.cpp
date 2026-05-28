#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "base_interfaces_demo/action/progress.hpp"

using base_interfaces_demo::action::Progress;
using namespace std::placeholders;

class ProgressActionServer : public rclcpp::Node
{
public:
  ProgressActionServer():Node("progress_action_server"){
    RCLCPP_INFO(this->get_logger(),"动作服务节点已创建！");
    action_server_ = rclcpp_action::create_server<Progress>(
      this,
      "progress",
      std::bind(&ProgressActionServer::handle_goal, this, _1, _2),    //处理目标请求的回调函数
      std::bind(&ProgressActionServer::handle_cancel, this, _1),    //处理取消请求的回调函数
      std::bind(&ProgressActionServer::handle_accepted, this, _1)   //生成连续反馈和结果的回调函数
    );
  }
private:
  rclcpp_action::Server<Progress>::SharedPtr action_server_;
  /*
    * 处理目标请求的回调函数
    * 这个函数在收到一个新的目标请求时被调用。它接受一个GoalUUID和一个指向Goal消息的共享指针作为参数，并返回一个GoalResponse枚举值，表示是否接受该目标请求。
  */
  rclcpp_action::GoalResponse handle_goal(
    const rclcpp_action::GoalUUID & uuid,
    std::shared_ptr<const Progress::Goal> goal)
  {
   if(goal->num<=1){
      RCLCPP_ERROR(this->get_logger(),"请求的目标必须大于1!");
      return rclcpp_action::GoalResponse::REJECT;
   }
    RCLCPP_INFO(this->get_logger(),"请求的目标值合法！");
    return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
  }

  /*
    * 处理接受目标后的回调函数
    * 这个函数在目标被接受后被调用。它接受一个指向ServerGoalHandle的共享指针作为参数，并返回一个AcceptResponse枚举值，表示是否接受该目标。
  */
  void handle_accepted(const std::shared_ptr<rclcpp_action::ServerGoalHandle<Progress>> goal_handle)
  {
    // 处理接受目标后的逻辑，例如启动一个新的线程来执行目标
    
  }
  /*
    * 处理取消目标的回调函数
    * 这个函数在收到一个取消请求时被调用。它接受一个指向ServerGoalHandle的共享指针作为参数，并返回一个CancelResponse枚举值，表示是否接受该取消请求。
  */
  rclcpp_action::CancelResponse handle_cancel(const std::shared_ptr<rclcpp_action::ServerGoalHandle<Progress>> goal_handle)
  {
    // 处理取消目标的逻辑，例如停止正在执行的目标
    RCLCPP_INFO(this->get_logger(),"收到取消请求！");
    return rclcpp_action::CancelResponse::ACCEPT;
  }

};

int main(int argc,char* argv[]){
  //初始化ROS2
  rclcpp::init(argc,argv);
  //创建一个节点
  auto action_server_node = std::make_shared<ProgressActionServer>();
  //spin ActionServer节点
  rclcpp::spin(action_server_node);
  //释放资源
  rclcpp::shutdown();
  return 0;
}