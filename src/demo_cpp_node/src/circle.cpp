#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <chrono>

using namespace std::chrono_literals;

class circlenode: public rclcpp::Node{
private:
rclcpp::TimerBase::SharedPtr time_;
rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;//发布者只能用指针

public:
explicit circlenode(const std::string &node_name):Node(node_name){//explicit意思是这个构造函数不允许应隐式转换/赋值
publisher_=this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel",10);//括号里是话题名字，用小海龟订阅的话题名
time_=this->create_wall_timer(1000ms,std::bind(&circlenode::timer_callback,this));
//这里主要关注std：：bind,下面注释了lambda写法
}
/*time_ = this->create_wall_timer(
    1000ms,
    [this]() {
        publisher_->publish(msg);
    }
);*/

void timer_callback(){
    auto msg=geometry_msgs::msg::Twist();
    msg.linear.x=1.0;
    msg.angular.z=0.5;
    publisher_->publish(msg);
}

};

int main(int argu,char** argv){
rclcpp::init(argu,argv);
auto node=std::make_shared<circlenode>("tuetlesim");
rclcpp::spin(node);
rclcpp::shutdown();
return 0;
}

