FROM gcc:14
WORKDIR /lab
COPY tree.c .
RUN gcc -Wall -Wextra -Werror -std=c17 tree.c -o /tree
USER 10001
CMD ["/tree","/tmp/lab.db"]
