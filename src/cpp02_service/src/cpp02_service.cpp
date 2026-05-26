#include "rclcpp/rclcpp.hpp"
#include "base_interfaces_demo/srv/add_ints.hpp"

using std::placeholders::_1;
using std::placeholders::_2;
using base_interfaces_demo::srv::AddInts;

class Service : public rclcpp::Node
{
public:
  Service() : Node("add_two_ints_service")
  {
    service_ = this->create_service<AddInts>(\
      "add_two_ints",\
      std::bind(&Service::add_two_ints_service, this, _1, _2));
  }
private:
  rclcpp::Service<AddInts>::SharedPtr service_;   //模板类是.msg的文件名
  void add_two_ints_service(AddInts::Request::SharedPtr req,\
    AddInts::Response::SharedPtr res)
  {
    res->sum = req->num1 + req->num2;
    RCLCPP_INFO(this->get_logger(), "Incoming request: num1=%d, num2=%d", req->num1, req->num2);
    RCLCPP_INFO(this->get_logger(), "Sending back response: [%d]", res->sum);

  }
};
int main(int argc,char *argv[])
{
  rclcpp::init(argc,argv);
  // 创建一个服务方节点
  auto service_node = std::make_shared<Service>();
  //传入节点
  rclcpp::spin(service_node);
  //销毁资源
  rclcpp::shutdown();

}