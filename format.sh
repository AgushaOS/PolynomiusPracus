#!/bin/bash

find . -type f \( -name "*.cpp" -o -name "*.h" \) | while read -r file; do
    echo "Форматируем: $file"
    astyle --style=google --indent=spaces=2 --suffix=none "$file"
done

echo "Форматирование завершено."
