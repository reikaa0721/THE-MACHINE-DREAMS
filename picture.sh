set -eo pipefail
python title.py
g++ -std=c++17 -O3 -ffast-math -march=native dream.cpp -o render
./render 0 4608 1 | ffmpeg -loglevel error -stats -f rawvideo -s 1280x720 -pix_fmt rgb24 -r 24 -i - -c:v libx264 -threads 2 -preset veryfast -crf 17 -maxrate 3550k -bufsize 6500k -pix_fmt yuv420p -g 48 -y silent.mp4
