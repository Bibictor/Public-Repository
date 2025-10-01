struct Coord {
    int x;
    int y;
};

struct Request {
    int operation;
    int key;
    string value1<255>;
    int N_value2;
    double V_value2<32>;
    Coord value3;
};

struct Response {
    int status;
    string value1<255>;
    int N_value2;
    double V_value2<32>;
    Coord value3;
};

program CLAVES_PROG {
    version CLAVES_VERS {
        Response SET_VALUE(Request) = 1;
        Response GET_VALUE(Request) = 2;
        Response MODIFY_VALUE(Request) = 3;
        Response DELETE_KEY(Request) = 4;
        int EXIST(Request) = 5;
        int DESTROY(void) = 6;
    } = 1;
} = 10049;