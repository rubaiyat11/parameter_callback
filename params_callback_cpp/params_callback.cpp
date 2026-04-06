#include "rclcpp/rclcpp.hpp"
#include <vector>
#include <string>

class TestParamsCallback : public rclcpp::Node
{
public:
    TestParamsCallback() : Node("test_params_rclcpp")
    {
        this->declare_parameter("robot_name", "DefaultBot");
        this->declare_parameter("robot_battery", 100);


        robot_name_ = this->get_parameter("robot_name").as_string();
        robot_battery_ = this->get_parameter("robot_battery").as_int();


        handle_ = this->add_on_set_parameters_callback(
            std::bind(&TestParamsCallback::paramsCallback, this, std::placeholders::_1)
        );
        
        RCLCPP_INFO(this->get_logger(), "Node started. Name: %s, Battery: %d", 
                    robot_name_.c_str(), robot_battery_);
    }

private:
    rcl_interfaces::msg::SetParametersResult paramsCallback(const std::vector<rclcpp::Parameter> &params)
    {
        rcl_interfaces::msg::SetParametersResult result;
        result.successful = true;
        result.reason = "success";

        for (const auto &param : params) {
            if (param.get_name() == "robot_name") {
                robot_name_ = param.as_string();
                RCLCPP_INFO(this->get_logger(), "Robot name updated to: %s", robot_name_.c_str());
            }
            if (param.get_name() == "robot_battery") {
                int val = param.as_int();
                if (val < 0 || val > 100) {
                    result.successful = false;
                    result.reason = "Battery must be between 0 and 100";
                } else {
                    robot_battery_ = val;
                    RCLCPP_INFO(this->get_logger(), "Battery updated to: %d", robot_battery_);
                }
            }
        }
        return result;
    }

    std::string robot_name_;
    int robot_battery_;
    OnSetParametersCallbackHandle::SharedPtr handle_;
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TestParamsCallback>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}