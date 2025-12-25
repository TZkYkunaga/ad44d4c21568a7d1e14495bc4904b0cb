FROM php:8.2-apache
RUN apt update && apt install libjs-jquery-jfeed -y

COPY src /var/www/html/

COPY flag.txt /flag.txt
RUN mv /flag.txt /flag-`cat /proc/sys/kernel/random/uuid`.txt

EXPOSE 80