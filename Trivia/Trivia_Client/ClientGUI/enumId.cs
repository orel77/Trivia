using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace ClientGUI
{
    enum enumId
    {
        //	Entering / exiting related .
        LOGIN_REQ = 10,
        LOGIN_RES = 11,
        LOGOUT_REQ = 12,
        LOGOUT_RES = 13,
        SIGNUP_REQ = 14,
        SIGNUP_RES = 15,
        SIGNOUT_REQ = 16,
        SIGNOUT_RES = 17,
        //  Adding a question
        ADD_QUESTION_REQ = 18,
        ADD_QUESTION_RES = 19,
        //	Getters related .
        GET_ROOMS_REQ = 20,
        GET_ROOMS_RES = 21,
        GET_ROOM_PLAYERS_REQ = 22,
        GET_ROOM_PLAYERS_RES = 23,
        GET_HIGH_SCORE_REQ = 24,
        GET_HIGH_SCORE_RES = 25,
        GET_PERSONAL_STATS_REQ = 26,
        GET_PERSONAL_STATS_RES = 27,
        GET_ROOM_STATE_REQ = 28,
        GET_ROOM_STATE_RES = 29,


        //	Room actions related .
        JOIN_ROOM_REQ = 30,
        JOIN_ROOM_RES = 31,
        CREATE_ROOM_REQ = 32,
        CREATE_ROOM_RES = 33,
        CLOSE_ROOM_REQ = 34,
        CLOSE_ROOM_RES = 35,
        START_ROOM_REQ = 36,
        START_ROOM_RES = 37,
        LEAVE_ROOM_REQ = 38,
        LEAVE_ROOM_RES = 39,

        // Mid game related .
        GET_GAME_RESULTS_REQ = 50,
        GET_GAME_RESULTS_RES = 51,
        SUBMIT_ANSWER_REQ = 52,
        SUBMIT_ANSWER_RES = 53,
        GET_QUESTION_REQ = 54,
        GET_QUESTION_RES = 55,
        LEAVE_GAME_REQ = 56,
        LEAVE_GAME_RES = 57,

        // Rosh berosh related.
        JOIN_ROSH_BEROSH_REQ = 41,
        JOIN_ROSH_BEROSH_RES = 42,

        // Error code .
        ERROR_MSG = 44
    };
}
