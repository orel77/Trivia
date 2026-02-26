using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace ClientGUI
{
    public struct RoshBeRoshResponse
    {
        public int status { get; set; }
        public int hasGameBegun { get; set; }
        public int questionCount { get; set; }
        public int answerTimeout { get; set; }
    }

}
