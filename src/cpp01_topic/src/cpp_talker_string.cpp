//1.导入头文件和命名空间
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

using namespace std::chrono_literals;

//定义一个发布方节点
class TalkerStringNode : public rclcpp::Node{
    public:
    //构造函数
    TalkerStringNode() : Node("talker_string"){
        RCLCPP_INFO(this->get_logger(), "talker_string node is created!");
        //3.1创建一个发布方
        publisher_ = this->create_publisher<std_msgs::msg::String>("topic_string", 10);
        //3.2创建一个定时器
        timer_ = this->create_wall_timer(1s, std::bind(&TalkerStringNode::timer_callback, this));
    }
    private:
    void timer_callback(){
        //3.3组织消息
        auto msg = std_msgs::msg::String();
        msg.data = "hello world " + std::to_string(count_);
        count_++;
        //3.4发布消息
        publisher_->publish(msg);
        RCLCPP_INFO(this->get_logger(), "publish msg: %s", msg.data.c_str());
    }
    //定义一个发布方
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
    //定义一个定时器
    rclcpp::TimerBase::SharedPtr timer_;
    //定义一个计数器
    size_t count_ = 0;
};

int main(int argc,char *argv[]){
    //2.初始化ros客户端
    rclcpp::init(argc, argv);
    //3.业务程序
    auto publisher_node = std::make_shared<TalkerStringNode>();
    rclcpp::spin(publisher_node);
    //4.释放资源
    rclcpp::shutdown();
    return 0;
}