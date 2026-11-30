#include "ransac.hpp"
#include <cmath>

CirclePrelim RANSAC(float* &vXsample, float* &vYsample, float threshold, float minInliersRatio) {
	int n = vXsample.size();
    // if (n < 3) return Circle(); // return 0 0 0

    // const float *pvXini = vXsample.data();
    // const float *pvYini = vYsample.data();

	// Быстрый аналитический расчет окружности по 3 точкам (вместо Minuit2)
	auto circleFrom3Points = [](const float *x, const float *y, double &x0, double &y0, double &R) {
		double x1 = x[0], y1 = y[0];
		double x2 = x[1], y2 = y[1];
		double x3 = x[2], y3 = y[2];

		double D = 2.0 * (x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));
		if (std::abs(D) < 1e-6) return false; // Точки лежат на одной прямой

		double sq1 = x1 * x1 + y1 * y1;
		double sq2 = x2 * x2 + y2 * y2;
		double sq3 = x3 * x3 + y3 * y3;

		x0 = (sq1 * (y2 - y3) + sq2 * (y3 - y1) + sq3 * (y1 - y2)) / D;
		y0 = (sq1 * (x3 - x2) + sq2 * (x1 - x3) + sq3 * (x2 - x1)) / D;
		R  = std::hypot(x1 - x0, y1 - y0);
		return true;
	};

    // ----- подсчёт inliers для заданной окружности -----
    auto countInliers = [&](double x0res, double y0res, double Rres) -> int {
        int cnt = 0;
        for (int i = 0; i < n; ++i)
        {
            double dist = fabs(hypot(vXsample[i] - x0res, vYsample[i] - y0res) - Rres);
            if (dist <= threshold) cnt++;
        }
        return cnt;
    };

    // ----- получение индексов inliers -----
    auto getInlierIndices = [&](double x0res, double y0res, double Rres) -> std::vector<int> {
        vector<int> idx;
        for (int i = 0; i < n; ++i)
        {
            double dist = fabs(hypot(vXsample[i] - x0res, vYsample[i] - y0res) - Rres);
            if (dist <= threshold) idx.push_back(i);
        }
        
        return idx;
    };

	// --- Устранение триплетов с прямыми по X или Y
    auto checkTripletLinearity = [&](const float *vX, const float *vY) -> Bool_t {
		if ( (vX[0]==vX[1] && vX[1]==vX[2] && vX[2]==vX[0]) || (vY[0]==vY[1] && vY[1]==vY[2] && vY[2]==vY[0]) )
			return false;
		else
 	 		return true;
 	};
 

    // ----- Перебор всех троек -----
    Circle Model;
    Circle bestModel;
    vector<int> bestInlierIndices;
    float tripletX[] {0., 0., 0.};
    float tripletY[] {0., 0., 0.};
	float dist_min = 6.1;
	float dist_max = 2.*55.;

	static std::atomic<int> counter{0};
	int id = counter.fetch_add(1);
	    
	TH2F hYXsum(Form("hYXsum_%d", id), "plot", 100, -100, 100, 100, -100, 100);
	    hYXsum.SetDirectory(nullptr);
	    
	TH1D hX(Form("hX_%d", id), "recon. X", 100, -100, 100);
	    hX.SetDirectory(nullptr);
	    
	TH1D hY(Form("hY_%d", id), "recon. Y", 100, -100, 100);
	    hY.SetDirectory(nullptr);
	    
	TH1D hR(Form("hR_%d", id), "recon. R", 100, 0, 100);
	    hR.SetDirectory(nullptr);
	

	// int CNT = 0, CNT_good = 0;
	double x0res, y0res, Rres;
	
    for (auto i = 0; i < n; ++i) 
    {
    	tripletX[0] = vXsample[i];
        tripletY[0] = vYsample[i];
        for (auto j = i + 1; j < n; ++j) 
        {
        	tripletX[1] = vXsample[j]; 
        	tripletY[1] = vYsample[j];                
            for (auto k = j + 1; k < n; ++k) 
            {						
            	tripletX[2] = vXsample[k]; 
				tripletY[2] = vYsample[k];
				
                x0res = 100;
                y0res = 100;
                Rres  = 100;

				if (!checkTripletLinearity(tripletX, tripletY))
					continue;
					
				double dist12 = sqrt( pow(tripletX[0]-tripletX[1], 2) + pow(tripletY[0]-tripletY[1], 2) );
				double dist23 = sqrt( pow(tripletX[1]-tripletX[2], 2) + pow(tripletY[1]-tripletY[2], 2) );
				double dist31 = sqrt( pow(tripletX[2]-tripletX[0], 2) + pow(tripletY[2]-tripletY[0], 2) );
				
				if ( (dist12 > dist_min && dist12 < dist_max) && (dist23 > dist_min && dist23 < dist_max) && (dist31 > dist_min && dist31 < dist_max) )
				{
					// cout << "passed" << endl;
					// cout << dist12 << " : " << dist23 << " : " << dist31 << endl;
					// if (!circleFrom3Points(tripletX, tripletY, x0, y0, R))
						// continue;
						// fitCircle = [](const vector<double> &vX, const vector<double> &vY, const double &x0ini, const double &y0ini, const double &Rini)
					double X_prelim = (tripletX[0] + tripletX[1] + tripletX[2]) / 3.;
					double Y_prelim = (tripletY[0] + tripletY[1] + tripletY[2]) / 3.;
					double R_prelim = 0;
					for (auto i = 0; i < 3; ++i)
						R_prelim += sqrt( pow(tripletX[i]-X_prelim, 2) + pow(tripletY[i]-Y_prelim, 2));
							
					circleFrom3Points(tripletX, tripletY, x0res, y0res, Rres);
					
					if (Rres <= 60 && Rres >= 35)
					{
						int inliers = countInliers(x0res, y0res, Rres);
						
						if (inliers >= minInliersRatio*n)
						{
							bestInlierIndices = getInlierIndices(x0res, y0res, Rres);

							hX.Fill(x0res);
							hY.Fill(y0res);
							hR.Fill(Rres);
							
							for (auto id : bestInlierIndices)
								hYXsum.Fill(vXsample[id], vYsample[id]);
							    
							// CNT_good++;	
						} else
							continue;
					} else
						continue;
				} else
					continue;

                
                // if (inliers > bestInliers) {
                    // bestInliers = inliers;
                    // bestModel = Circle(x0, y0, R);
                    
                // }
            }
        }
    }
}