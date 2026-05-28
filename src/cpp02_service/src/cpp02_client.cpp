#include "rclcpp/rclcpp.hpp"
#include "base_interfaces_demo/srv/add_ints.hpp"

using base_interfaces_demo::srv::AddInts;

class service_client : public rclcpp::Node
{
    public:
    service_client():Node("add_two_ints_client"){
        RCLCPP_INFO(this->get_logger(),"客户端已创建");
        client_ = this->create_client<AddInts>("add_two_ints");
    }
    //服务器连接就绪
    bool connect_server(){
        while(!client_->wait_for_service(std::chrono::seconds(1))){//等待服务器连接，超时时间为1秒,如果连接成功则返回true，否则返回false
            if(!rclcpp::ok()){
                RCLCPP_ERROR(rclcpp::get_logger("rclcpp"),"客户端被中断，退出");
                return false;
            }
            RCLCPP_INFO(this->get_logger(),"正在等待服务器连接...");
        }
        return true;
    }
    //发送请求并等待响应
    auto send_request(int32_t num1,int32_t num2){
        auto request = std::make_shared<AddInts::Request>();
        request->num1 = num1;
        request->num2 = num2;
        return client_->async_send_request(request);       
    }

    private:
    rclcpp::Client<AddInts>::SharedPtr client_;

};

int main(int argc, char *argv[]){
    if(argc!=3)
    {
        RCLCPP_ERROR(rclcpp::get_logger("rclcpp"),"请输入两个整形参数");
        return 0;
    }
    //初始化客户端
    rclcpp::init(argc,argv);
    //创建一个客户端节点
    auto client_node = std::make_shared<service_client>();
    bool flag = client_node->connect_server();
    if(!flag){
        RCLCPP_ERROR(client_node->get_logger(),"连接服务器失败");
    }
    auto response=client_node->send_request(atoi(argv[1]),atoi(argv[2]));
    if(rclcpp::spin_until_future_complete(client_node,response)!=rclcpp::FutureReturnCode::SUCCESS){
        RCLCPP_ERROR(client_node->get_logger(),"请求失败");
    }else{
        RCLCPP_INFO(client_node->get_logger(),"请求成功，结果是：%d",response.get()->sum);
    }

    //释放客户端资源
    rclcpp::shutdown();
    return 0;
}