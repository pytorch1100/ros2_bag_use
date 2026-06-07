#include <iostream>
#include <functional>
#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/imu.hpp>
#include <rosbag2_transport/reader_writer_factory.hpp>

class ReadBagNode : public rclcpp::Node     // 
{
public:
    ReadBagNode(std::string& bag_filename) : Node("mynode")
    {
        m_imu_publisher = this->create_publisher<sensor_msgs::msg::Imu>("/livox/imu", 10);     // 创建订阅者
        // 创建定时器，10ms一次读取bag文件，提取imu话题，并存入了一个bag文件中
        m_timer = this->create_wall_timer(std::chrono::milliseconds(10), [this](){
            this->timer_callback();
        });

        // 在构造函数中打开bag文件
        rosbag2_storage::StorageOptions storage_options;
        storage_options.uri = bag_filename;
        m_reader = rosbag2_transport::ReaderWriterFactory::make_reader(
            storage_options
        ); // ReaderWriterFactory一个类，基于存储选项创建a compressed or uncompressed reader or writer
        m_reader->open(storage_options);
    }

private:

    void timer_callback()
    {

    }


    // 发布者成员变量，使用共享指针类型
    rclcpp::Publisher<sensor_msgs::msg::Imu>::SharedPtr  m_imu_publisher;   // 发布者，需要填写发布的消息类型

    // 创建定时器成员变量
    rclcpp::TimerBase::SharedPtr m_timer;

    // 创建rosbag2_cpp reader
    std::unique_ptr<rosbag2_cpp::Reader> m_reader;


};




int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cerr << "缺少参数,请输入bag文件路径" << std::endl;
    }
    std::string bag_name = argv[1];
    std::cout << "bag_name: " << bag_name << std::endl;

    rclcpp::init(argc, argv);   // 初始化
    std::shared_ptr<ReadBagNode> ptr_node = std::make_shared<ReadBagNode>(bag_name);
    rclcpp::spin(ptr_node);
    rclcpp::shutdown();

    return 0;
}