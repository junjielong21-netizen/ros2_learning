/*
需求：
1.动作通信服务端
2.客户端提供一个整型目标值
3.响应值为从1到目标值的连续累加，连续反馈值为每1s反馈计算的进度。
4.用户可以ctrl+c取消目标。
5.取消后用户端和客户端结束。
*/

/*代码实现*/
/*步骤*/
/*
1.导入头文件
2.初始化ros2客户端
3.节点类定义
  3.1构造函数中创建一个动作服务端对象，并绑定处理目标请求、取消请求和接受目标后的回调函数
  3.2目标请求回调函数：检查目标值，打印日志；
  3.3取消请求回调函数：打印日志，接受取消请求；
  3.4接受目标后的回调函数：启动一个新的线程来执行目标
    3.4.1生成连续反馈：每1s计算一次进度并反馈给客户端
    3.4.2生成最终结果：计算最终结果并反馈给客户端
    3.4.3处理取消请求：如果收到取消请求，停止执行目标并反馈取消结果给客户端
4.spin()并且传入节点指针对象
5.释放资源
*/

//导入头文件
//1.rclcpp...头文件包含Node类和ROS2客户端库的功能
//2.rclcpp_action...头文件包含ActionServer类和ROS2动作通信库的功能
//3.base_interfaces_demo/action/progress.hpp...头文件包含Progress动作接口类型
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "base_interfaces_demo/action/progress.hpp"

using base_interfaces_demo::action::Progress;
using GoalHandleProgress = rclcpp_action::ServerGoalHandle<Progress>;

/*
std::shared_ptr<...> rclcpp_action::create_server<...>
(ProgressActionServer *node, const std::string &name, 
std::function<...> handle_goal, 
std::function<...> handle_cancel, 
std::function<...> handle_accepted, 
const rcl_action_server_options_t &options = rcl_action_server_get_default_options(), //-->>保持默认值即可 
rclcpp::CallbackGroup::SharedPtr group = nullptr)   //-->>保持默认值即可
*/
//动作服务端节点类
class ProgressActionServer : public rclcpp::Node
{
public:
  ProgressActionServer():Node("progress_action_server"){
    action_server_ = rclcpp_action::create_server<Progress>(
      this,
      "action_progress",
      std::bind(&ProgressActionServer::handle_goal, this, std::placeholders::_1, std::placeholders::_2),
      std::bind(&ProgressActionServer::handle_cancel, this, std::placeholders::_1),
      std::bind(&ProgressActionServer::handle_accepted, this, std::placeholders::_1)
    );
  }
private:
  //动作服务端对象
  rclcpp_action::Server<Progress>::SharedPtr action_server_;

  rclcpp_action::GoalResponse handle_goal(
    const rclcpp_action::GoalUUID & uuid,
    std::shared_ptr<const Progress::Goal> goal)
  {
    (void)uuid;
    RCLCPP_INFO(this->get_logger(), "收到动作目标值: %ld", goal->num);

    if (goal->num <= 0) {
      RCLCPP_WARN(this->get_logger(), "目标值必须大于0，当前目标值: %ld", goal->num);
      return rclcpp_action::GoalResponse::REJECT;
    }

    return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
  }

  rclcpp_action::CancelResponse handle_cancel(
    const std::shared_ptr<GoalHandleProgress> goal_handle)
  {
    (void)goal_handle;
    RCLCPP_INFO(this->get_logger(), "收到取消动作目标请求");
    return rclcpp_action::CancelResponse::ACCEPT;
  }

  void handle_accepted(const std::shared_ptr<GoalHandleProgress> goal_handle)
  {
    std::thread{
      std::bind(&ProgressActionServer::execute, this, std::placeholders::_1),
      goal_handle
    }.detach();
  }

  void execute(const std::shared_ptr<GoalHandleProgress> goal_handle)
  {
    const auto goal = goal_handle->get_goal();
    auto feedback = std::make_shared<Progress::Feedback>();
    auto result = std::make_shared<Progress::Result>();
    int64_t sum = 0;
    rclcpp::Rate loop_rate(1);

    for (int64_t i = 1; i <= goal->num; ++i) {
      if (goal_handle->is_canceling()) {
        result->sum = sum;
        goal_handle->canceled(result);
        RCLCPP_INFO(this->get_logger(), "动作目标已取消，当前累加结果: %ld", sum);
        return;
      }

      sum += i;
      feedback->progress = static_cast<double>(i) / goal->num;
      goal_handle->publish_feedback(feedback);
      RCLCPP_INFO(this->get_logger(), "当前进度: %.2f%%", feedback->progress * 100.0);
      loop_rate.sleep();
    }

    if (rclcpp::ok()) {
      result->sum = sum;
      goal_handle->succeed(result);
      RCLCPP_INFO(this->get_logger(), "动作目标执行完成，最终累加结果: %ld", sum);
    }
  }
};

int main(int argc,char* argv[]){
  //初始化客户端
  rclcpp::init(argc,argv);
  //spin()并且传入节点指针对象
  rclcpp::spin(std::make_shared<ProgressActionServer>());
  //释放资源
  rclcpp::shutdown();
}