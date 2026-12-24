package movierating;

import org.apache.hadoop.mapreduce.Job;
import org.apache.hadoop.fs.Path;
import org.apache.hadoop.io.FloatWritable;
import org.apache.hadoop.io.Text;
import org.apache.hadoop.mapreduce.lib.input.FileInputFormat;
import org.apache.hadoop.mapreduce.lib.output.FileOutputFormat;

public class GenreMovieRating {
	public static void main(String[] args) throws Exception{
		if (args.length!= 2){
			System.err.println("Usage: GenreMovieRation <input path> <output path>");
			System.exit(-1);
		}
		
		// Creating MapReduce job
		Job job = new Job();
		job.setJarByClass(GenreMovieRating.class);
		job.setJobName("Movie Genre Rating");
		
		// Input and Output for the job
		FileInputFormat.setInputPaths(job, new Path(args[0]));
		FileOutputFormat.setOutputPath(job, new Path(args[1]));
		
		// Mapper and Reducer class
		job.setMapperClass(MovieRatingMapper.class);
		job.setReducerClass(MovieRatingReducer.class);
		
		// Output key, FloatWritable is used instead of IntWritable is because average will be calculated in Reducer.
		job.setOutputKeyClass(Text.class);
		job.setOutputValueClass(FloatWritable.class);
		
		// Wait for complete
		boolean success = job.waitForCompletion(true);
		System.out.print("\nStudent Name: Teo Zen Shuen\nStudent ID: 105272516\n");
		System.exit(success ? 0 : 1);
	}
	
}
