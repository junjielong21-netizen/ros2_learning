#include "rclcpp/rclcpp.hpp"
#include "base_interfaces_demo/msg/student.hpp"

using namespace std::chrono_literals;
class TalkerStudentNode:public rclcpp::Node{
public:
    TalkerStudentNode():Node("student_talker"),count_(0){
        RCLCPP_INFO(this->get_logger(),"TalkerStudentNode has been started.");
        publisher_ = this->create_publisher<base_interfaces_demo::msg::Student>("student_info",10);
        timer_ = this->create_wall_timer(std::chrono::seconds(1),std::bind(&TalkerStudentNode::timer_callback,this));
    }
private:
    size_t count_;
    rclcpp::Publisher<base_interfaces_demo::msg::Student>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
    void timer_callback(){
        //组织消息并发布
        auto message = base_interfaces_demo::msg::Student();
        message.name = "student"+std::to_string(count_);
        message.age = 20+count_;
        message.height = 1.75+0.01*count_;
        publisher_->publish(message);
        //打印日志
        RCLCPP_INFO(this->get_logger(),"Publishing student info: name=%s, age=%d, height=%.2f",
                    message.name.c_str(),message.age,message.height);
        count_++;
    }
};

int main(int argc,char *argv[]){
    rclcpp::init(argc,argv);
    auto studentTalkerNode = std::make_shared<TalkerStudentNode>();
    rclcpp::spin(studentTalkerNode);
    rclcpp::shutdown();
    return 0;
}
