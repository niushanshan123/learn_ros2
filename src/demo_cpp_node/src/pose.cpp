#include <rclcpp/rclcpp.hpp>
#include <geometry_msgs/msg/twist.hpp>
#include <chrono>
#include <turtlesim/msg/pose.hpp>


using namespace std::chrono_literals;//加了这句后面就可以直接数字+时间单位了

class posenode: public rclcpp::Node{
private:
//rclcpp::TimerBase::SharedPtr time_;
rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_;//发布者只能用指针
rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr subscriber_; //定义一个订阅者
double target_x_=1.0;
double target_y_=1.0;
double k_=1.0;
double max_speed_=3.0;

public:
explicit posenode(const std::string &node_name):Node(node_name){//explicit意思是这个构造函数不允许应隐式转换/赋值
publisher_=this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel",10);//括号里是话题名字，用小海龟订阅的话题名
//time_=this->create_wall_timer(1000ms,std::bind(&posenode::timer_callback,this));
//这里主要关注std：：bind,下面注释了lambda写法

subscriber_=this->create_subscription<turtlesim::msg::Pose>("/turtle1/pose",10,std::bind(&posenode::pose_callback,this,std::placeholders::_1));//括号里是话题名字，用小海龟发布的话题名
}
/*time_ = this->create_wall_timer(
    1000ms,
    [this]() {
        publisher_->publish(msg);
    }
);*/

void pose_callback(const turtlesim::msg::Pose::SharedPtr pose ){  //参数：收到数据的共享指针
    //1.获取当前位置
    auto current_x=pose->x;
    auto current_y=pose->y;
    RCLCPP_INFO(get_logger(),"当前x=%f,y=%f",current_x,current_y);
    
     // 2. 计算目标位置和当前之间的距离和角度差
auto distance = std::sqrt(
    (target_x_ - current_x) * (target_x_ - current_x) +
    (target_y_ - current_y) * (target_y_ - current_y)
);

auto angle = std::atan2((target_y_ - current_y), (target_x_ - current_x)) - pose->theta;

// 3. 控制速度
auto msg = geometry_msgs::msg::Twist();

if (distance > 0.1) {
    if (fabs(angle) > 0.2) {
        msg.angular.z = fabs(angle);
    } else {
        msg.linear.x = k_* distance;
    }
}

// 4. 限制线速度最大值
if (msg.linear.x > max_speed_) {
    msg.linear.x = max_speed_;
}
publisher_->publish(msg);
}

};

int main(int argu,char** argv){
rclcpp::init(argu,argv);
auto node=std::make_shared<posenode>("tuetle_pose_control");
rclcpp::spin(node);
rclcpp::shutdown();
return 0;
}