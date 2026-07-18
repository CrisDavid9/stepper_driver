#include <hardware_interface/system_interface.hpp>
#include <hardware_interface/types/hardware_interface_return_values.hpp>
#include <hardware_interface/types/hardware_interface_type_values.hpp>
#include <hardware_interface/hardware_info.hpp>

#include <rclcpp/rclcpp.hpp>
#include <vector>
#include <libserial/SerialPort.h>

namespace stepper_driver
{

class StepperHardware : public hardware_interface::SystemInterface
{
public:
    CallbackReturn on_init(
        const hardware_interface::HardwareInfo & info) override;

    CallbackReturn on_activate(
        const rclcpp_lifecycle::State &) override;

    CallbackReturn on_deactivate(
        const rclcpp_lifecycle::State &) override;

    std::vector<hardware_interface::StateInterface>
    export_state_interfaces() override;

    std::vector<hardware_interface::CommandInterface>
    export_command_interfaces() override;

    hardware_interface::return_type read(
        const rclcpp::Time &,
        const rclcpp::Duration &) override;

    hardware_interface::return_type write(
        const rclcpp::Time &,
        const rclcpp::Duration &) override;

private:
    std::string shaft_ = "";
    std::string device_ = "";

    LibSerial::SerialPort serial_;

    double direction_ = 0;
    double steps_ = 0;
    double radians_ = 0.0;
};
}