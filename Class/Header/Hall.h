#pragma once
#include <string>
#include <iostream>
#include <map>
#include <memory>
#include <functional>

class Session;

class Hall {
 private:
  int num;
  int num_seat;
  std::string name;
  std::map<std::string, std::shared_ptr<Session>, std::less<>> schedule;

 public:
  Hall(int num, int num_seat, const std::string& name);

  void in_num(int num);
  void in_num_seat(int num_seat);
  void in_name(const std::string_view& name_);

  void add_session_to_schedule(const std::string& time_str, std::shared_ptr<Session> session);
  void print_schedule() const;

  void out_num() const;
  void out_num_seat() const;
  void out_name() const;
  void out_h() const;

  int get_num() const;
  int get_num_seat() const;
  std::string get_name() const;

  friend std::ostream& operator<<(std::ostream& os, const Hall& h);
  friend std::istream& operator>>(std::istream& is, Hall& h);
};