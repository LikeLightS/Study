package movierating;

import java.io.IOException;

import org.apache.hadoop.io.FloatWritable;
import org.apache.hadoop.io.Text;
import org.apache.hadoop.mapreduce.Reducer;

public class MovieRatingReducer extends Reducer <Text, FloatWritable, Text, FloatWritable> {
	
	// Declared here prevent declaration in every loop.
	private FloatWritable result = new FloatWritable();
	private float sum = 0;
	private int count = 0;
	private float average = 0;
	
	@Override
	public void reduce(Text key, Iterable<FloatWritable> values, Context context)
	throws IOException, InterruptedException{
		
		// Reset to 0 every loop
		sum = 0;
		count = 0;
		average = 0;
		
		// Loop through all likes value for each genre
		for (FloatWritable value : values){
			sum += value.get();
			count ++;
		}
		
		// Check count larger than 0 to prevent dividing by 0.
		if (count > 0){
			average = sum / count;
		}
		
		result.set(average);
		context.write(key, result);
		// Output : ("Genre" , "Average likes of this genre")
	}
}
