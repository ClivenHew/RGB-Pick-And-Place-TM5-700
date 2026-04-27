# Copyright 2016 Open Source Robotics Foundation, Inc.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

import rclpy
import numpy as np
from rclpy.node import Node
from std_msgs.msg import String
from sensor_msgs.msg import Image

class Depth(Node):

    def __init__(self):
        super().__init__('minimal_subscriber')
        self.subscription = self.create_subscription(
            Image,
            '/camera/camera/depth/image_rect_raw',
            self.listener_callback,
            10)
        self.subscription  # prevent unused variable warning
        self.publisher = self.create_publisher(String, 'average_depth', 10)

    def listener_callback(self, msg):
        # Assuming the image is 640x480 and data is uint16
        depth_array = np.frombuffer(msg.data, dtype=np.uint16).reshape(msg.height, msg.width)
        
        # Define the center square
        center_x, center_y = msg.width // 2, msg.height // 2
        square_size = 100  # Change this to change the size of the square
        start_x, end_x = center_x - square_size // 2, center_x + square_size // 2
        start_y, end_y = center_y - square_size // 2, center_y + square_size // 2

        # Extract the center square and calculate its average depth, ignoring zeros
        center_square = depth_array[start_y:end_y, start_x:end_x]
        non_zero_depths = center_square[center_square > 0]
        if non_zero_depths.size > 0:
            average_depth = non_zero_depths.mean()
            self.get_logger().info('Average depth: "%s"' % average_depth)
            
            # Create a String message and publish it
            msg = String()
            msg.data = 'Average depth: "%s"' % average_depth
            self.publisher.publish(msg)
        else:
            self.get_logger().info('No depth data available.')
        
        

def main(args=None):
    rclpy.init(args=args)

    depth = Depth()

    rclpy.spin(depth)

    rclpy.shutdown()


if __name__ == '__main__':
    main()
