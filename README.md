# Video QR Timestamp Parser
Scan QR codes from a video stream and print each unique QR value with the timestamp (ms) where it was first seen.

## Dependencies
- [OpenCV](http://opencv.org/) (tested with 3.2.0)
- [ZBar bar code reader](http://zbar.sourceforge.net/) (tested with 0.10)

## Build
```bash
git clone https://github.com/LucianBuzzo/video-qr-timestamp-parser.git
cd video-qr-timestamp-parser
mkdir build
cd build
cmake ..
make
```

## Usage
```bash
./video-qr-code-scanner [video_path] [sample_period_seconds]
```

Arguments:
- `video_path` (optional): path to the input video file. Defaults to `test-1.mp4`.
- `sample_period_seconds` (optional): how frequently frames are sampled for QR detection. Must be a positive number. Defaults to `0.5`.

Example:
```bash
./video-qr-code-scanner ./my-video.mp4 0.25
```

## Example Output
All codes detected in sampled video frames are printed, e.g.:

![video frame](doc/frame.png "Video Frame")

```text
QR code detected at 532ms    >> "Ver1"
QR code detected at 1064ms   >> "http://en.m.wikipedia.org/"
QR code detected at 1596ms   >> "http://www.shopify.com/"
QR code detected at 2128ms   >> "Hello :)"
```

## FAQ
### Install ZBar
```bash
wget http://downloads.sourceforge.net/zbar/0.10/zbar-0.10.tar.bz2
tar xf zbar-0.10.tar.bz2
cd zbar-0.10
export CFLAGS=""
./configure --prefix=/usr/local --without-gtk --without-python --disable-video
make
sudo make install
```
