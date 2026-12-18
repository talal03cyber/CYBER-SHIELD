
FROM gcc:14

RUN apt-get update && apt-get install -y libasio-dev

WORKDIR /app

COPY . .

WORKDIR /app/backend

RUN g++ -std=c++17 -I crow/include web_main.cpp person1.cpp person2.cpp -o cyber_server -pthread

CMD ["./cyber_server"]
EXPOSE 18080
