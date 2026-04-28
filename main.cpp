#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/videoio.hpp>
#include <zbar.h>

#include <cstdlib>
#include <iostream>
#include <string>
#include <unordered_set>

using namespace std;

int detect_codes(zbar::ImageScanner &scanner, cv::Mat &frame, unordered_set<string> &strings, double timestamp) {
  cv::Mat grey;
  cv::cvtColor(frame, grey, cv::COLOR_BGR2GRAY);

  zbar::Image image(grey.cols,              // width
                    grey.rows,              // height
                    "Y800",                 // format
                    (uchar *)grey.data,     // data
                    grey.cols * grey.rows); // length

  int n = scanner.scan(image);

  for (auto code = image.symbol_begin(); code != image.symbol_end(); ++code) {
    if (strings.find(code->get_data()) == strings.end()) {
      cout << "QR code detected at " << timestamp << "ms    >> \"" << code->get_data() << "\"" << endl;
      strings.insert(code->get_data());
    }
  }

  return n;
}

int main(int argc, char **argv) {
  string input_path = "test-1.mp4";

  // How often the video should be sampled for a QR code, in seconds; increase
  // this number for higher performance, but lower accuracy.
  double sample_period = 0.5;

  if (argc > 1) {
    input_path = argv[1];
  }

  if (argc > 2) {
    char *end = nullptr;
    sample_period = strtod(argv[2], &end);
    if (end == argv[2] || (end && *end != '\0') || sample_period <= 0) {
      cerr << "Invalid sample_period_seconds: '" << argv[2] << "'. Expected a positive number." << endl;
      cerr << "Usage: ./video-qr-code-scanner [video_path] [sample_period_seconds]" << endl;
      return 1;
    }
  }

  cout << "Starting capture from: " << input_path << endl;
  cout << "Sampling period: " << sample_period << "s" << endl;

  cv::VideoCapture capture(input_path);
  if (!capture.isOpened()) {
    cerr << "Unable to open video file: " << input_path << endl;
    return 1;
  }

  zbar::ImageScanner scanner;
  scanner.set_config(zbar::ZBAR_NONE, zbar::ZBAR_CFG_ENABLE, 0);    // disable all symbologies
  scanner.set_config(zbar::ZBAR_QRCODE, zbar::ZBAR_CFG_ENABLE, 1);   // enable QR Code only

  unordered_set<string> strings;

  double fps = capture.get(cv::CAP_PROP_FPS);
  cout << fps << " FPS" << endl;

  int tick = 0;

  while (capture.isOpened()) {
    tick++;
    cv::Mat frame;
    capture >> frame;

    if (tick > (sample_period * fps)) {
      tick = 0;

      if (!frame.empty()) {
        double timestamp = capture.get(cv::CAP_PROP_POS_MSEC);
        detect_codes(scanner, frame, strings, timestamp);
      } else {
        break;
      }
    }
  }

  capture.release();
  return 0;
}
