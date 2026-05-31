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
//4.base_interfaces_demo/action/detail/progress__struct.hpp...头文件包含Progress动作接口类型的结构体定义
//5.memory...头文件包含智能指针
//6.rate...头文件包含Rate类，用于控制循环频率
//7.thread...头文件包含线程类，用于创建线程
#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "base_interfaces_demo/action/progress.hpp"
#include <base_interfaces_demo/action/detail/progress__struct.hpp>
#include <memory>
#include <rclcpp/rate.hpp>
#include <rclcpp/utilities.hpp>
#include <thread>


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
    RCLCPP_INFO(this->get_logger(), "动作服务端节点启动");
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
  //目标请求回调函数:检查目标值是否大于1.
  rclcpp_action::GoalResponse handle_goal(const rclcpp_action::GoalUUID& goal_uuid,\
  std::shared_ptr<const Progress::Goal> goal){
    (void) goal_uuid;
    int64_t target = goal->num;
    if(target <= 1){
      RCLCPP_ERROR(this->get_logger(), "目标值必须大于1");
      return rclcpp_action::GoalResponse::REJECT;
    }
    return rclcpp_action::GoalResponse::ACCEPT_AND_EXECUTE;
  }
  //取消请求回调函数:打印日志，接受取消请求.
  rclcpp_action::CancelResponse handle_cancel(std::shared_ptr<GoalHandleProgress> goal_handle){
    (void) goal_handle;
    RCLCPP_INFO(this->get_logger(), "取消目标");
    return rclcpp_action::CancelResponse::ACCEPT;
  }

  //接受目标后的回调函数:启动一个新的线程来执行目标
  void handle_accepted(std::shared_ptr<GoalHandleProgress> goal_handle){
    std::thread(std::bind(&ProgressActionServer::execute_goal, this, goal_handle)).detach();
  }
  //执行目标的线程函数
  void execute_goal(std::shared_ptr<GoalHandleProgress> goal_handle){
    //生成连续时间反馈
    auto goal = goal_handle->get_goal();
    rclcpp::Rate rate(1.0);
    std::shared_ptr<Progress::Feedback> feedback = std::make_shared<Progress::Feedback>();
    std::shared_ptr<Progress::Result> result = std::make_shared<Progress::Result>();
    int64_t sum = 0;
    
    for(int i=0;i<goal->num;i++){
      sum += i;
      //如果用户取消，则停止执行目标并反馈取消结果给客户端
      if(goal_handle->is_canceling()){
        result->sum = sum;
        RCLCPP_INFO(this->get_logger(), "用户取消目标");
        goal_handle->canceled(result);
        return;
      }
      feedback->progress = double(i)/goal->num;
      goal_handle->publish_feedback(feedback);
      RCLCPP_INFO(this->get_logger(), "当前进度: %.2f%%", (feedback->progress)*100);
      rate.sleep();
    }
    //生成最终结果
    if(rclcpp::ok()){
      result->sum = sum;
      RCLCPP_INFO(this->get_logger(), "当前进度:100%%，目标执行完成，结果为: %ld", result->sum);
      goal_handle->succeed(result);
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