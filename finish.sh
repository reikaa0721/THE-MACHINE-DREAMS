set -e
mkdir -p public
ffmpeg -loglevel error -i silent.mp4 -i mix.wav -c:v copy -c:a aac -b:a 192k -movflags +faststart -y public/dream.mp4
ffmpeg -loglevel error -ss 94 -i public/dream.mp4 -frames:v 1 -q:v 2 -y public/sea.jpg
