/*
需求:提交一个整形数字作为目标值，将目标值发送给动作服务端，处理服务器发送的连续反馈和最终结果
流程：
1导入头文件
2.初始化ROS2
3.创建动作客户端节点
  3.1创建动作客户端
  3.2发送请求
  3.3处理连续反馈
  3.4处理最终结果
4.spin()节点
5.释放资源


*/

#include "rclcpp/rclcpp.hpp"
#include "rclcpp_action/rclcpp_action.hpp"
#include "base_interfaces_demo/action/progress.hpp"
#include "rclcpp_action/client_goal_handle.hpp"
#include <cstdint>
#include <functional>

using base_interfaces_demo::action::Progress;

class ProgressActionClient : public rclcpp::Node
{
public:
  ProgressActionClient():Node("progress_action_client"){
    RCLCPP_INFO(this->get_logger(),"动作通信客户端节点已创建！");
    //创建动作客户端
    this->action_client_ = rclcpp_action::create_client<Progress>(
      this,
      "action_progress");
  }
  void send_goal(int64_t num){
    //连接服务器
    while(!action_client_->wait_for_action_server(std::chrono::seconds(1))){
      RCLCPP_INFO(this->get_logger(), "等待动作服务端启动中...");
      if(!rclcpp::ok()){
        RCLCPP_ERROR(this->get_logger(), "连接失败，关闭客户端！");
        return ;
      }
    }
    /*发送具体请求*/
    //创建目标请求
    auto goal = Progress::Goal();
    goal.num = num;
    //创建请求选项
    auto send_goal_options = rclcpp_action::Client<Progress>::SendGoalOptions();
    //处理请求函数
    send_goal_options.goal_response_callback = std::bind(&ProgressActionClient::handle_goal_response, this, std::placeholders::_1);
    //处理连续反馈
    send_goal_options.feedback_callback = std::bind(&ProgressActionClient::handle_feedback, this, std::placeholders::_1,std::placeholders::_2);
    //处理最终响应
    send_goal_options.result_callback = std::bind(&ProgressActionClient::handle_result, this, std::placeholders::_1);
    //发送请求
    auto future=action_client_->async_send_goal(goal,send_goal_options);
  }
private:
  //动作客户端对象
  rclcpp_action::Client<Progress>::SharedPtr action_client_;
  //处理目标请求回调函数
  void handle_goal_response(rclcpp_action::ClientGoalHandle<Progress>::SharedPtr goal_handle){
    if(!goal_handle){
      RCLCPP_ERROR(this->get_logger(), "目标请求失败");
    }else{
      RCLCPP_INFO(this->get_logger(), "目标请求成功,正在处理中！");
    }
  }

  //处理连续反馈回调函数
  void handle_feedback(rclcpp_action::ClientGoalHandle<Progress>::SharedPtr goal_handle,const std::shared_ptr<const Progress::Feedback> feedback){
    (void) goal_handle;
    auto progress=feedback->progress;
    RCLCPP_INFO(this->get_logger(), "当前进度：%.2f%%",progress*100);
  }
  //处理最终结果回调函数
  void handle_result(const rclcpp_action::ClientGoalHandle<Progress>::WrappedResult & result){
    if(result.code==rclcpp_action::ResultCode::SUCCEEDED){
      RCLCPP_INFO(this->get_logger(), "目标执行成功，结果为: %ld",result.result->sum);
    }else{
      RCLCPP_ERROR(this->get_logger(), "目标执行失败");
    }
  }
};

int main(int argc,char* argv[]){
  //检验参数合法性
  if(argc!=2){
    RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "请输入一个整形数字");
    return 1;
  }
  //初始化ROS2
  rclcpp::init(argc,argv);
  //创建一个节点
  auto action_client_node = std::make_shared<ProgressActionClient>();
  //发送请求
  action_client_node->send_goal(std::atoi(argv[1]));
  //spin ActionClient节点
  rclcpp::spin(action_client_node);
  //释放资源
  rclcpp::shutdown();
  return 0;
}