FROM ubuntu:20.04

# Project: TCP Server v1.0
LABEL project="Project: TCP Server v1.0"

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y qt5-default build-essential

WORKDIR /app/server
COPY . /app/server

RUN qmake && make

EXPOSE 12345

CMD ["./tcp_server"]