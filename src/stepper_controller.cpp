#include <controller_interface/controller_interface.hpp>
#include <rclcpp/rclcpp.hpp>
#include <pluginlib/class_list_macros.hpp>

using CallbackReturn = controller_interface::CallbackReturn;

namespace stepper_controller
{

class StepBounceController : public controller_interface::ControllerInterface
{
public:

  CallbackReturn on_init() override
  {
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_configure(const rclcpp_lifecycle::State &) override
  {
    start_ = 0;
    target_ = 200;
    dir_ = 1;
    count_ = 0.0;

    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_activate(const rclcpp_lifecycle::State &) override
  {
    return CallbackReturn::SUCCESS;
  }

  CallbackReturn on_deactivate(const rclcpp_lifecycle::State &) override
  {
    return CallbackReturn::SUCCESS;
  }

  controller_interface::InterfaceConfiguration
  command_interface_configuration() const override
  {
    return {
      controller_interface::interface_configuration_type::INDIVIDUAL,
      {"shaft_joint/direction"}
    };
  }

  controller_interface::InterfaceConfiguration
  state_interface_configuration() const override
  {
    return {
      controller_interface::interface_configuration_type::INDIVIDUAL,
      {"shaft_joint/steps"}
    };
  }

  controller_interface::return_type update(
      const rclcpp::Time &,
      const rclcpp::Duration &) override
  {
    if (command_interfaces_.empty())
      return controller_interface::return_type::ERROR;

    count_ = state_interfaces_[0].get_value();

    if (count_ <= start_)
      dir_ = 1;
    else if (count_ >= target_)
      dir_ = -1;

    command_interfaces_[0].set_value(dir_);

    return controller_interface::return_type::OK;
  }

private:

  int start_{0};
  int target_{200};
  int dir_{1};
  double count_{0};
};

}

PLUGINLIB_EXPORT_CLASS(
  stepper_controller::StepBounceController,
  controller_interface::ControllerInterface
)