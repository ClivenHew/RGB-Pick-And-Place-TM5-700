import numpy as np
import rclpy
from std_msgs.msg import Float64MultiArray

# Initialize ROS
rclpy.init()

# Create a node
node = rclpy.create_node('joint_predictor')

# Create a publisher
pub = node.create_publisher(Float64MultiArray, 'joint_values', 10)

# Your data
z = np.array([334.14, 284.14, 234.14])
joints = np.array([
    [1.494525438, -0.523424243, -0.432667122, -0.623082543, -1.548281579, -0.144862328]
])

# Calculate the coefficients for the linear regression
coefficients = np.polyfit(z, joints, 1)

# Predict the joint radians for a new z-axis value
new_z = z[-1] - 50
predicted_joints = np.polyval(coefficients, new_z)

# Create a message with the predicted joint values
msg = Float64MultiArray()
msg.data = predicted_joints

# Publish the message
pub.publish(msg)

# Spin the node so it can process callbacks
rclpy.spin(node)

# Shutdown ROS
rclpy.shutdown()