#include "base_interfaces_demo/msg/student.hpp"
#include "rclcpp/rclcpp.hpp"
using namespace std::chrono_literals;

class ListenerStudentNode:public rclcpp::Node{
public:
    ListenerStudentNode():Node("student_listener"){
        RCLCPP_INFO(this->get_logger(),"订阅节点已创建！");
        subscription_ = this->create_subscription<base_interfaces_demo::msg::Student>("student_info",10,\
            std::bind(&ListenerStudentNode::listener_callback,this,std::placeholders::_1));
    }
private:
    rclcpp::Subscription<base_interfaces_demo::msg::Student>::SharedPtr subscription_;
    void listener_callback(const base_interfaces_demo::msg::Student& msg){
        RCLCPP_INFO(this->get_logger(),"订阅到学生信息:姓名=%s, 年龄=%d, 身高=%.2f",
                    msg.name.c_str(),msg.age,msg.height);
    }
};

int main(int argc,char *argv[]){
    rclcpp::init(argc,argv);
    auto studentListenerNode = std::make_shared<ListenerStudentNode>();
    rclcpp::spin(studentListenerNode);
    rclcpp::shutdown();
    return 0;
}
