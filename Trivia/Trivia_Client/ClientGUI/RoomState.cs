using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace ClientGUI
{
    public class RoomState
    {
       public int status { get; set; }
       public int hasGameBegun { get; set; }
       public string players { get; set; }
       public int questionsCount { get; set; }
       public int answerTimeout { get; set; }
    }
}
