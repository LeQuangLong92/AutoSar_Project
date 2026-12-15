#!/system/bin/sh

LOOP_COUNT=${1:-4}

echo "=== [Android TV] BAT DAU STRESS TEST ($LOOP_COUNT CHU KY) ==="

# 1. Xoa logcat cu va chay ngam bo loc loi nghiem trong in thang ra UART
logcat -c
logcat -v threadtime *:E | grep -iE --line-buffered "ANR in|FATAL EXCEPTION|signal 11|OutOfMemoryError" &
LOGCAT_PID=$!

# 2. Vong lap gia lap thao tac nguoi dung tren Android TV
i=1
while [ "$i" -le "$LOOP_COUNT" ]
do
    echo ">>> [Android TV] Chu ky $i / $LOOP_COUNT - $(date +%H:%M:%S)"
    
    input keyevent 3    # Phim Home
    sleep 1
    input keyevent 19   # Phim Dieu huong Len (DPAD_UP)
    sleep 1
    input keyevent 20   # Phim Dieu huong Xuong (DPAD_DOWN)
    sleep 1
    input keyevent 24   # Tang am luong (VOLUME_UP)
    sleep 1
    input keyevent 25   # Giam am luong (VOLUME_DOWN)
    sleep 1

    # Kiem tra nhanh luong RAM con trong
    grep -E "MemTotal|MemAvailable" /proc/meminfo
    
    i=$((i + 1))
done

# 3. Tat tien trinh loc logcat ngam va bao hoan thanh
kill -9 $LOGCAT_PID 2>/dev/null
echo "=== [Android TV] HOAN THANH STRESS TEST ==="