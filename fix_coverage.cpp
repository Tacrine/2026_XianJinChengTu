 std::string text=std::ifstream("interface.cpp").rdbuf();
 std::string old="case 6: item->setText(QString(\"%1%\").arg(res.coverage, 0, 'f', 2)); break;\n";
 auto pos=text.find(old);
 if (pos==std::string::npos) { std::cerr << "not found\n"; return 1; }
 text.erase(pos, old.size());
 std::ofstream("interface.cpp") << text;
 std::cout << "removed\n"; return 0;