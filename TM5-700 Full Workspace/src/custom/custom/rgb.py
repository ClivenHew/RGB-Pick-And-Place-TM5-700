import rclpy
import numpy as np
from rclpy.node import Node
from std_msgs.msg import String
from sensor_msgs.msg import Image

class RGB(Node):

    def __init__(self):
        super().__init__('RGB')
        self.rgb_subscription = self.create_subscription(
            Image,
            '/camera/camera/color/image_raw',
            self.listener_callback,
            10)
        self.rgb_subscription  # prevent unused variable warning
        self.publisher = self.create_publisher(String, 'rgb', 10)

    def listener_callback(self, msg):
        # Reshape data into an HxWx3 Numpy array
        img = np.frombuffer(msg.data, dtype=np.uint8).reshape(msg.height, msg.width, -1)

        # Calculate the center of the image
        center_row, center_col = img.shape[0] // 2, img.shape[1] // 2

        # Define the size of your ROI
        roi_size = 100  # replace with your value

        # Define the start and end indices for your ROI
        start_row, end_row = center_row - roi_size // 2, center_row + roi_size // 2
        start_col, end_col = center_col - roi_size // 2, center_col + roi_size // 2

        # Select the region of interest from the image
        roi = img[start_row:end_row, start_col:end_col]

        # Calculate the average RGB values for the ROI
        avg_color_per_row = np.average(roi, axis=0)
        rgb = np.average(avg_color_per_row, axis=0)
        rgb = np.average(avg_color_per_row, axis=0)
            
        self.get_logger().info('RGB Value: "%s"' % np.array2string(rgb))
        red = rgb[0]
        green = rgb[1]
        blue = rgb[2]

        #Find the surface that is similar in colour to Blue
        if blue >= 130:
            self.get_logger().info('Blue Detected')
            msg = String()
            msg.data = "Blue"
            self.publisher.publish(msg)
        #Find the surface that is simlar in colour to Red
        elif red >= 120:
            self.get_logger().info('Red Detected')
            msg = String()
            msg.data = "Red"
            self.publisher.publish(msg)


def main(args=None):
    rclpy.init(args=args)

    rgb = RGB()

    rclpy.spin(rgb)

    rclpy.shutdown()


if __name__ == '__main__':
    main()
