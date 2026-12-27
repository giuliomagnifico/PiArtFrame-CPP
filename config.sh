#!/bin/bash

set -u

file="./main.c"
default_minutes=15

read -r -p "Enter the number of minutes to render the new image on the display [$default_minutes]: " minutes
minutes=${minutes:-$default_minutes}

minutes=${minutes#"${minutes%%[!0]*}"}
case "$minutes" in
    ""|*[!0-9]*)
        echo "Error: please enter a positive integer number of minutes."
        exit 1
        ;;
esac

seconds=$((minutes * 60))
new_line="static constexpr unsigned long SecondsBetweenImages = $seconds;"

if [ ! -f "$file" ]; then
    echo "Error: File $file not found!"
    exit 1
fi

if ! grep -q '^static constexpr unsigned long SecondsBetweenImages = ' "$file"; then
    echo "Error: SecondsBetweenImages setting not found in $file"
    exit 1
fi

if ! grep -Fxq "$new_line" "$file"; then
    sed -i "s|^static constexpr unsigned long SecondsBetweenImages = .*;|$new_line|" "$file"
    echo "Updated $file with the new update interval of $minutes minutes ($seconds seconds)."
fi

show_spinner() {
    local pid="$1"
    local delay=0.1
    local spinstr='|/-\\'

    echo "Compiling the project with 'make', please wait..."
    while kill -0 "$pid" 2>/dev/null; do
        printf " [%c]  " "$spinstr"
        spinstr="${spinstr#?}${spinstr%${spinstr#?}}"
        sleep "$delay"
        printf "\b\b\b\b\b\b"
    done
    printf "      \b\b\b\b\b\b"
}

make -j2 &
make_pid=$!
show_spinner "$make_pid"

if wait "$make_pid"; then
    echo "Compilation completed successfully!"
else
    status=$?
    echo "Error: compilation failed with exit code $status."
    exit "$status"
fi

read -r -p "Would you like to add a cron job to launch PiArtFrame at boot? (yes/no): " response

case "$response" in
    yes)
        current_dir=$(pwd)
        cron_job="@reboot sleep 15 && cd \"$current_dir\" && ./piArtFrame"
        comment="##PiArtFrame"

        if crontab -l 2>/dev/null | grep -Fqx "$cron_job"; then
            echo "Cron job already exists."
        else
            echo "Adding PiArtFrame to the current user's crontab for @reboot..."
            (crontab -l 2>/dev/null; echo "$comment"; echo "$cron_job") | crontab -
            echo "Cron job added successfully! After reboot, the system will wait 15 seconds and then launch PiArtFrame."
        fi
        ;;
    no)
        echo "Okay, the cron job was not added. You can add it manually later if needed."
        ;;
    *)
        echo "Invalid response. Please answer yes or no."
        exit 1
        ;;
esac
