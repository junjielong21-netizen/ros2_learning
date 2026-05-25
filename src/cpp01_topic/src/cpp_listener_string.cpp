/* 
 * @brief 一个订阅方节点
 * @流程
 * 1.导入头文件和命名空间
 * 2.初始化ros客户端
 * 3.创建一个订阅方节点
 * 4.业务程序
 * 5.释放资源
*/

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
using namespace std::chrono_literals;

class ListenerStringNode:public rclcpp::Node{
public:
    ListenerStringNode():Node("listener_string"){
        RCLCPP_INFO(this->get_logger(),"listener_string node is created!");
        //3.1创建一个订阅方
        subscription_ = this->create_subscription<std_msgs::msg::String>("topic_string", 10, std::bind(&ListenerStringNode::topic_callback, \
            this, std::placeholders::_1));
    }
private:
    void topic_callback(const std_msgs::msg::String& msg){
        RCLCPP_INFO(this->get_logger(), "subscribe msg: %s", msg.data.c_str());
    }
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
};
int main(int argc,char *argv[]){
    //2.初始化客户端
    rclcpp::init(argc, argv);
    //3.创建一个订阅方节点
    auto listener_node = std::make_shared<ListenerStringNode>();
   //4.业务程序
    rclcpp::spin(listener_node);
   //5.释放资源
   rclcpp::shutdown();
}
